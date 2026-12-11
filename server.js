// =========================================================================
// SERVER CLOUD RENDER + MONGODB ATLAS - SMART GLASSES V4 HYBRID (V21.9 SYNC)
// Đồng bộ 100% hai chiều với Firmware ESP32-S3 & Web Local (web_ui.h)
// =========================================================================
const express = require('express');
const cors = require('cors');
const path = require('path');
const mongoose = require('mongoose');

const app = express();
app.use(cors());
app.use(express.json({ limit: '32kb' }));

// ==========================================
// 1. KẾT NỐI MONGODB ATLAS AN TOÀN (ENV VAR)
// ==========================================
const MONGO_URI = process.env.MONGO_URI;

if (!MONGO_URI) {
    console.warn("⚠️ CHƯA CẤU HÌNH BIẾN MÔI TRƯỜNG MONGO_URI! Server chạy chế độ RAM Cache tốc độ cao.");
} else {
    mongoose.connect(MONGO_URI, { serverSelectionTimeoutMS: 5000 })
        .then(async () => {
            console.log("✅ Đã kết nối MongoDB Atlas thành công!");
            await warmLogCache();
        })
        .catch(err => console.error("❌ Lỗi kết nối MongoDB:", err.message));
}

// ==========================================
// 2. SCHEMA NHẬT KÝ & PHÂN LOẠI 6 NHÓM AAC
// ==========================================
const logSchema = new mongoose.Schema({
    timestamp: { type: Date, default: Date.now },
    sentence: { type: String, required: true, maxlength: 260 },
    attention: { type: Number, default: 0 },
    meditation: { type: Number, default: 95 },
    cfi: { type: Number, default: 12 },
    category: { type: String, default: 'feel' },
    severity: { type: String, enum: ['normal', 'warning', 'emergency'], default: 'normal' }
});
const Log = mongoose.model('Log', logSchema);

function classifySentence(sentence) {
    const s = String(sentence || '').toUpperCase();
    if (s.includes('SOS') || s.includes('CẤP CỨU') || s.includes('CO GIẬT') || s.includes('TÉ NGÃ') || s.includes('QUÁ NHIỆT') || s.includes('70°C')) {
        return { category: 'pain', severity: 'emergency' };
    }
    if (s.includes('120 PHÚT') || s.includes('CHỐNG LOÉT')) {
        return { category: 'hygiene', severity: 'warning' };
    }
    if (s.includes('ĐAU') || s.includes('NHỨC') || s.includes('KHÓ THỞ') || s.includes('VẾT MỔ') ||
        s.includes('VẾT THƯƠNG') || s.includes('TÊ MỎI') || s.includes('TAY CHÂN') ||
        s.includes('CHÓNG MẶT') || s.includes('BUỒN NÔN') || s.includes('NGỨA') || s.includes('MỎI LƯNG') || s.includes('MỎI CỔ')) {
        return { category: 'pain', severity: 'warning' };
    }
    if (s.includes('NƯỚC') || s.includes('UỐNG') || s.includes('ĂN') || s.includes('CƠM') ||
        s.includes('CHÁO') || s.includes('SÚP') || s.includes('SỮA') || s.includes('THUỐC') ||
        s.includes('TRÁI CÂY') || s.includes('KHÁT') || s.includes('ĐÓI')) {
        return { category: 'food', severity: 'normal' };
    }
    if (s.includes('VỆ SINH') || s.includes('NGỒI') || s.includes('NẰM') || s.includes('NGHIÊNG') ||
        s.includes('LẬT') || s.includes('TRỞ MÌNH') || s.includes('CHĂN') || s.includes('GỐI') ||
        s.includes('GIƯỜNG') || s.includes('LAU NGƯỜI') || s.includes('LAU MẶT') || s.includes('THAY ÁO') ||
        s.includes('QUẦN ÁO') || s.includes('TƯ THẾ')) {
        return { category: 'hygiene', severity: 'normal' };
    }
    if (s.includes('BÁC SĨ') || s.includes('Y TÁ') || s.includes('ĐIỀU DƯỠNG') || s.includes('NGƯỜI NHÀ') ||
        s.includes('GIA ĐÌNH') || s.includes('HUYẾT ÁP') || s.includes('HÔ HẤP') || s.includes('ĐỜM') ||
        s.includes('XOA BÓP') || s.includes('GỌI')) {
        return { category: 'care', severity: 'normal' };
    }
    if (s.includes('ĐÈN') || s.includes('QUẠT') || s.includes('RƠ-LE') || s.includes('NÓNG') ||
        s.includes('LẠNH') || s.includes('ĐỌC BÁO') || s.includes('SÁCH BÁO') || s.includes('TẠM NGHỈ') ||
        s.includes('KHÓA') || s.includes('BẬT') || s.includes('TẮT')) {
        return { category: 'iot', severity: 'normal' };
    }
    return { category: 'feel', severity: 'normal' };
}

// ==========================================
// 3. BỘ NHỚ ĐỆM RAM (CACHE LOG + TELEMETRY V21.9)
// ==========================================
const MAX_CACHED_LOGS = 200;
let cachedLogs = [];
let logsVersion = 0;
let lastLogText = '';
let lastLogEpoch = 0;

async function warmLogCache() {
    try {
        if (mongoose.connection.readyState !== 1) return;
        const rows = await Log.find().sort({ timestamp: -1 }).limit(MAX_CACHED_LOGS).lean();
        cachedLogs = rows;
        logsVersion++;
        console.log(`📦 Đã nạp ${cachedLogs.length} bản ghi lịch sử vào RAM Cache.`);
    } catch (err) {
        console.error("Lỗi warmLogCache:", err.message);
    }
}

let telemetryData = {
    isSleeping: false,
    isControlLocked: false,
    isFatigueLocked: false,
    fatigueSecLeft: 0,
    enableAutoLock: false,
    imuUndoMode: 1,
    scanSpeed: 'MEDIUM',
    signalQuality: 200,
    attention: 0,
    meditation: 95,
    cfi: 12,
    coreTemp: 46.5,
    temperature: 34.5,
    pitch: 0,
    roll: 0,
    battery: 100,
    voltage: 5.0,
    current: 110,
    power: 550,
    shuntVoltage: 0,
    powerSource: 'USB_5V',
    delta: 0,
    theta: 0,
    irDelta: 0,
    irThresh: 30.0,
    imuThresh: 17.5,
    tinymlConf: 96.5,
    tinymlUs: 32,
    inputMode: 'HYBRID',
    nodMode: 'DUAL',
    relay1: false,
    relay2: false,
    rgbLed: true,
    gwLightPct: 100,
    gwFanPct: 100,
    gwTimerSec: 0,
    gwTemp: 38.0,
    gwRssi: -55,
    gatewayOnline: false,
    gatewayIp: '',
    netMode: 'CONNECTING',
    localIp: '0.0.0.0',
    staticMinutes: 0,
    lastSentence: '',
    wifiSsid: '',
    wifiRssi: 0,
    uptime: 0,
    lastUpdate: 0
};

// ==========================================
// 4. HÀNG ĐỢI LỆNH ĐIỀU KHIỂN 2 CHIỀU (TTL 60 GIÂY)
// ==========================================
const ALLOWED_STATIC_COMMANDS = new Set([
    'LOCK_REST', 'UNLOCK_REST',
    'LOCK_CONTROL', 'UNLOCK_CONTROL',
    'AUTO_LOCK_ON', 'AUTO_LOCK_OFF',
    'UNDO_MODE_0', 'UNDO_MODE_1', 'UNDO_MODE_2',
    'INPUT_HYBRID', 'INPUT_IR', 'INPUT_NOD',
    'SENS_LIGHT', 'SENS_HEAVY', 'SENS_DUAL',
    'SPEED_SLOW', 'SPEED_MEDIUM', 'SPEED_FAST', 'SPEED_VFAST',
    'REMOTE_UNDO', 'RGB_ON', 'RGB_OFF',
    'R1_ON', 'R1_OFF', 'R2_ON', 'R2_OFF',
    'RESET_BEDSORE', 'RECONNECT_ROUTER',
    'IR_AUTO_TUNE', 'IMU_AUTO_TUNE',
    'IDLE', 'NONE'
]);

function isValidCommand(cmd) {
    if (!cmd || typeof cmd !== 'string') return false;
    if (ALLOWED_STATIC_COMMANDS.has(cmd)) return true;
    // Cho phép lệnh chỉnh PWM MOSFET Đèn/Quạt và Hẹn giờ tắt từ xa: GW_PWM:1,65 | GW_PWM:2,70 | GW_TIMER:30
    if (/^GW_PWM:[12],\d{1,3}$/.test(cmd)) return true;
    if (/^GW_TIMER:\d{1,3}$/.test(cmd)) return true;
    return false;
}

const COMMAND_TTL_MS = 60 * 1000;
let commandQueue = [];
let commandSeq = 0;

function pruneExpiredCommands() {
    const now = Date.now();
    commandQueue = commandQueue.filter(item => item.expiresAt > now);
}

function popNextCommand() {
    pruneExpiredCommands();
    if (commandQueue.length === 0) return null;
    return commandQueue.shift();
}

function peekNextCommand() {
    pruneExpiredCommands();
    if (commandQueue.length === 0) return null;
    return commandQueue[0];
}

// ==========================================
// 5. CÁC ENDPOINT API ĐỒNG BỘ LOCAL <-> GLOBAL
// ==========================================

app.get('/health', (req, res) => {
    const ageSec = telemetryData.lastUpdate ? Math.floor((Date.now() - telemetryData.lastUpdate) / 1000) : null;
    res.status(200).json({
        status: 'ok',
        uptimeSec: Math.floor(process.uptime()),
        dbConnected: mongoose.connection.readyState === 1,
        cachedLogs: cachedLogs.length,
        pendingCommands: commandQueue.length,
        lastTelemetryAgeSec: ageSec
    });
});

// Nhận Telemetry từ ESP32-S3 hoặc từ Web Local Bridge VÀ trả về lệnh điều khiển đang chờ
app.post('/api/telemetry', (req, res) => {
    const b = req.body || {};
    const num = (v, fallback) => (typeof v === 'number' && Number.isFinite(v)) ? v : fallback;
    const bool = (v, fallback) => (typeof v === 'boolean') ? v : fallback;
    const str = (v, fallback, maxLen = 64) => (typeof v === 'string' && v.length > 0 && v.length <= maxLen) ? v : fallback;

    telemetryData = {
        ...telemetryData,
        isSleeping: bool(b.isSleeping, telemetryData.isSleeping),
        isControlLocked: bool(b.isControlLocked, telemetryData.isControlLocked),
        isFatigueLocked: bool(b.isFatigueLocked, telemetryData.isFatigueLocked),
        fatigueSecLeft: num(b.fatigueSecLeft, telemetryData.fatigueSecLeft),
        enableAutoLock: bool(b.enableAutoLock, telemetryData.enableAutoLock),
        imuUndoMode: num(b.imuUndoMode, telemetryData.imuUndoMode),
        scanSpeed: str(b.scanSpeed, telemetryData.scanSpeed, 16),
        signalQuality: num(b.signalQuality, telemetryData.signalQuality),
        attention: num(b.attention, telemetryData.attention),
        meditation: num(b.meditation, telemetryData.meditation),
        cfi: num(b.cfi, telemetryData.cfi),
        coreTemp: num(b.coreTemp, telemetryData.coreTemp),
        temperature: num(b.temperature, telemetryData.temperature),
        pitch: num(b.pitch, telemetryData.pitch),
        roll: num(b.roll, telemetryData.roll),
        battery: num(b.battery, telemetryData.battery),
        voltage: num(b.voltage, telemetryData.voltage),
        current: num(b.current, telemetryData.current),
        power: num(b.power, telemetryData.power),
        shuntVoltage: num(b.shuntVoltage, telemetryData.shuntVoltage),
        powerSource: str(b.powerSource, telemetryData.powerSource, 16),
        delta: num(b.delta, telemetryData.delta),
        theta: num(b.theta, telemetryData.theta),
        irDelta: num(b.irDelta, telemetryData.irDelta),
        irThresh: num(b.irThresh, telemetryData.irThresh),
        imuThresh: num(b.imuThresh, telemetryData.imuThresh),
        tinymlConf: num(b.tinymlConf, telemetryData.tinymlConf),
        tinymlUs: num(b.tinymlUs, telemetryData.tinymlUs),
        inputMode: str(b.inputMode, telemetryData.inputMode, 16),
        nodMode: str(b.nodMode, telemetryData.nodMode, 16),
        relay1: bool(b.relay1, telemetryData.relay1),
        relay2: bool(b.relay2, telemetryData.relay2),
        rgbLed: bool(b.rgbLed, telemetryData.rgbLed),
        gwLightPct: num(b.gwLightPct, telemetryData.gwLightPct),
        gwFanPct: num(b.gwFanPct, telemetryData.gwFanPct),
        gwTimerSec: num(b.gwTimerSec, telemetryData.gwTimerSec),
        gwTemp: num(b.gwTemp, telemetryData.gwTemp),
        gwRssi: num(b.gwRssi, telemetryData.gwRssi),
        gatewayOnline: bool(b.gatewayOnline, telemetryData.gatewayOnline),
        gatewayIp: typeof b.gatewayIp === 'string' ? b.gatewayIp.slice(0, 32) : telemetryData.gatewayIp,
        netMode: str(b.netMode, telemetryData.netMode, 20),
        localIp: str(b.localIp, telemetryData.localIp, 32),
        staticMinutes: num(b.staticMinutes, telemetryData.staticMinutes),
        lastSentence: typeof b.lastSentence === 'string' && b.lastSentence.trim() ? b.lastSentence.trim().slice(0, 220) : telemetryData.lastSentence,
        wifiSsid: typeof b.wifiSsid === 'string' ? b.wifiSsid.slice(0, 36) : telemetryData.wifiSsid,
        wifiRssi: num(b.wifiRssi, telemetryData.wifiRssi),
        uptime: num(b.uptime, telemetryData.uptime),
        lastUpdate: Date.now()
    };

    const nextCmd = popNextCommand();
    res.status(200).json({
        ok: true,
        cmd: nextCmd ? nextCmd.command : 'NONE',
        cmdId: nextCmd ? nextCmd.id : 0,
        duration: nextCmd ? nextCmd.duration : 0
    });
});

// Bộ bắn Push Notification 24/7 từ Server về điện thoại kể cả khi tắt màn hình / không mở Web
const NTFY_TOPIC = process.env.NTFY_TOPIC || 'kinh-ir-410231';
async function dispatchServerMobilePush(sentence, severity, cfiVal = 12) {
    if (severity !== 'emergency' && severity !== 'warning') return;
    const isEmerg = (severity === 'emergency');
    const title = isEmerg ? 'BÁO ĐỘNG KHẨN CẤP - KÍNH THÔNG MINH' : 'NHẮC CHĂM SÓC Y TẾ - KÍNH THÔNG MINH';
    const timeStr = new Date().toLocaleTimeString('vi-VN', { timeZone: 'Asia/Ho_Chi_Minh', hour12: false });
    try {
        await fetch('https://ntfy.sh', {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({
                topic: NTFY_TOPIC,
                title: title,
                message: `[${timeStr}] ${sentence} (Mỏi cổ CFI: ${cfiVal}%)`,
                priority: isEmerg ? 5 : 4,
                tags: isEmerg ? ['rotating_light', 'sos', 'warning'] : ['bell', 'medical_symbol'],
                click: 'https://kinh-ir.onrender.com'
            })
        });
    } catch (e) { console.error('Push err:', e.message); }
}

// Nhận bản tin giao tiếp / cảnh báo từ ESP32-S3 hoặc Web Local (có khử trùng lặp 5 giây)
app.post('/api/logs', async (req, res) => {
    try {
        const rawSentence = typeof req.body?.sentence === 'string' ? req.body.sentence.trim().slice(0, 260) : '';
        if (!rawSentence) {
            return res.status(400).json({ ok: false, error: 'Thiếu nội dung sentence' });
        }

        const nowMs = Date.now();
        // Khử trùng lặp nếu cả ESP32-S3 và Browser Bridge cùng gửi 1 câu trong vòng 5 giây
        if (rawSentence === lastLogText && (nowMs - lastLogEpoch < 5000) && cachedLogs.length > 0) {
            return res.status(200).json({ ok: true, deduplicated: true, id: cachedLogs[0]._id });
        }
        lastLogText = rawSentence;
        lastLogEpoch = nowMs;

        const attention = Number.isFinite(Number(req.body.attention)) ? Number(req.body.attention) : telemetryData.attention;
        const meditation = Number.isFinite(Number(req.body.meditation)) ? Number(req.body.meditation) : 95;
        const cfi = Number.isFinite(Number(req.body.cfi)) ? Number(req.body.cfi) : telemetryData.cfi;
        const { category, severity } = classifySentence(rawSentence);
        dispatchServerMobilePush(rawSentence, severity, cfi);

        telemetryData.lastSentence = rawSentence;

        let savedDoc = {
            _id: 'mem-' + nowMs + '-' + Math.floor(Math.random() * 1000),
            timestamp: new Date(nowMs),
            sentence: rawSentence,
            attention,
            meditation,
            cfi,
            category,
            severity
        };

        if (mongoose.connection.readyState === 1) {
            try {
                const newLog = new Log({
                    sentence: rawSentence,
                    attention,
                    meditation,
                    cfi,
                    category,
                    severity
                });
                const doc = await newLog.save();
                savedDoc = doc.toObject();
            } catch (dbErr) {
                console.error("Lỗi MongoDB (giữ RAM Cache):", dbErr.message);
            }
        }

        cachedLogs.unshift(savedDoc);
        if (cachedLogs.length > MAX_CACHED_LOGS) cachedLogs.length = MAX_CACHED_LOGS;
        logsVersion++;

        res.status(200).json({ ok: true, id: savedDoc._id, category, severity });
    } catch (error) {
        console.error("Lỗi khi lưu log:", error.message);
        res.status(500).json({ ok: false, error: 'Lỗi server' });
    }
});

// Trả dữ liệu từ RAM Cache cho Web Global
app.get('/api/data', (req, res) => {
    const nowMs = Date.now();
    const ageMs = telemetryData.lastUpdate ? Math.max(0, nowMs - telemetryData.lastUpdate) : -1;
    res.json({
        telemetry: { ...telemetryData, ageMs },
        serverNow: nowMs,
        logs: cachedLogs,
        logsVersion,
        pendingCommands: commandQueue.length,
        dbConnected: mongoose.connection.readyState === 1
    });
});

// Nhận lệnh điều khiển từ Web Global xếp vào hàng đợi xuống Kính S3 & Gateway C3
app.post('/api/command', (req, res) => {
    const cmd = typeof req.body?.command === 'string' ? req.body.command.trim().toUpperCase() : 'NONE';
    if (!isValidCommand(cmd)) {
        return res.status(400).json({ status: 'error', message: 'Lệnh không hợp lệ: ' + cmd });
    }

    if (cmd === 'IDLE' || cmd === 'NONE') {
        commandQueue = [];
        return res.json({ status: 'success', command: 'NONE', queued: 0 });
    }

    const duration = Number.isFinite(Number(req.body?.duration)) ? Math.max(0, Math.min(7200, Number(req.body.duration))) : 0;
    pruneExpiredCommands();

    // Cập nhật phản hồi tức thì trên RAM Cache để giao diện Global mượt ngay khi bấm
    if (cmd === 'R1_ON') telemetryData.relay1 = true;
    else if (cmd === 'R1_OFF') telemetryData.relay1 = false;
    else if (cmd === 'R2_ON') telemetryData.relay2 = true;
    else if (cmd === 'R2_OFF') telemetryData.relay2 = false;
    else if (cmd === 'INPUT_HYBRID') telemetryData.inputMode = 'HYBRID';
    else if (cmd === 'INPUT_IR') telemetryData.inputMode = 'IR_ONLY';
    else if (cmd === 'INPUT_NOD') telemetryData.inputMode = 'NOD_ONLY';
    else if (cmd === 'SENS_LIGHT') telemetryData.nodMode = 'LIGHT';
    else if (cmd === 'SENS_HEAVY') telemetryData.nodMode = 'HEAVY';
    else if (cmd === 'SENS_DUAL') telemetryData.nodMode = 'DUAL';
    else if (cmd === 'SPEED_SLOW') telemetryData.scanSpeed = 'SLOW';
    else if (cmd === 'SPEED_MEDIUM') telemetryData.scanSpeed = 'MEDIUM';
    else if (cmd === 'SPEED_FAST') telemetryData.scanSpeed = 'FAST';
    else if (cmd === 'SPEED_VFAST') telemetryData.scanSpeed = 'VFAST';
    else if (cmd === 'RGB_ON') telemetryData.rgbLed = true;
    else if (cmd === 'RGB_OFF') telemetryData.rgbLed = false;
    else if (cmd === 'LOCK_CONTROL') telemetryData.isControlLocked = true;
    else if (cmd === 'UNLOCK_CONTROL') telemetryData.isControlLocked = false;
    else if (cmd === 'AUTO_LOCK_ON') telemetryData.enableAutoLock = true;
    else if (cmd === 'AUTO_LOCK_OFF') telemetryData.enableAutoLock = false;
    else if (cmd === 'UNDO_MODE_1') telemetryData.imuUndoMode = 1;
    else if (cmd === 'UNDO_MODE_2') telemetryData.imuUndoMode = 2;
    else if (cmd === 'UNDO_MODE_0') telemetryData.imuUndoMode = 0;
    else if (cmd === 'RESET_BEDSORE') telemetryData.staticMinutes = 0;
    else if (cmd.startsWith('GW_PWM:1,')) {
        const pct = parseInt(cmd.split(',')[1], 10) || 100;
        telemetryData.gwLightPct = pct;
        telemetryData.relay1 = pct > 0;
    } else if (cmd.startsWith('GW_PWM:2,')) {
        const pct = parseInt(cmd.split(',')[1], 10) || 100;
        telemetryData.gwFanPct = pct;
        telemetryData.relay2 = pct > 0;
    } else if (cmd.startsWith('GW_TIMER:')) {
        const mins = parseInt(cmd.split(':')[1], 10) || 0;
        telemetryData.gwTimerSec = mins * 60;
    }

    commandQueue = commandQueue.filter(item => item.command !== cmd);
    if (commandQueue.length >= 12) commandQueue.shift();

    const entry = {
        id: ++commandSeq,
        command: cmd,
        duration,
        expiresAt: Date.now() + COMMAND_TTL_MS
    };
    commandQueue.push(entry);
    console.log(`-> Đưa lệnh vào hàng đợi (#${entry.id}, TTL 60s): ${cmd}`);

    res.json({ status: 'success', id: entry.id, command: cmd, queued: commandQueue.length });
});

app.get('/api/command', (req, res) => {
    const nextCmd = peekNextCommand();
    res.send(nextCmd ? nextCmd.command : 'NONE');
});

// ==========================================
// 6. PHỤC VỤ GIAO DIỆN WEB GLOBAL
// ==========================================
app.use(express.static(__dirname));
app.get('/', (req, res) => {
    res.sendFile(path.join(__dirname, 'index.html'));
});

const PORT = process.env.PORT || 10000;
app.listen(PORT, () => {
    console.log(`🚀 Server Cloud Smart Glasses V4 Hybrid (V21.9) đang chạy tại port ${PORT}`);
});
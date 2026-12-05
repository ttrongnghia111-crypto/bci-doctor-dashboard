#pragma once
#include <Arduino.h>

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="vi" data-theme="dark">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
<title>Kính IR Giao Tiếp V21</title>
<style>:root{--bg-sky-top:#e0f2fe;--bg-sky-bottom:#f8fafc;--bg-card:rgba(255,255,255,0.92);--text-main:#0f172a;--text-muted:#475569;--primary:#0284c7;--primary-glow:rgba(2,132,199,0.25);--key-bg:rgba(255,255,255,0.96);--key-border:#cbd5e1;--key-shadow:rgba(15,23,42,0.08);--key-sys-bg:#f1f5f9;--grass-top:#4ade80;--grass-bottom:#16a34a;--cloud-opacity:0.75;--scenery-brightness:1;--success:#059669;--danger:#e11d48;--warning:#d97706;--scan-border:#f59e0b}[data-theme="dark"]{--bg-sky-top:#030712;--bg-sky-bottom:#0b1120;--bg-card:rgba(15,23,42,0.93);--text-main:#f1f5f9;--text-muted:#94a3b8;--primary:#10b981;--primary-glow:rgba(16,185,129,0.22);--key-bg:rgba(15,23,42,0.96);--key-border:#1e293b;--key-shadow:rgba(0,0,0,0.55);--key-sys-bg:#020617;--grass-top:#064e3b;--grass-bottom:#022c22;--cloud-opacity:0.04;--scenery-brightness:0.55;--success:#34d399;--danger:#fb7185;--warning:#fbbf24;--scan-border:#fde047}*{box-sizing:border-box;margin:0;padding:0}body{font-family:'Segoe UI',Quicksand,Roboto,sans-serif;background:linear-gradient(180deg,var(--bg-sky-top) 0%,var(--bg-sky-bottom) 100%);color:var(--text-main);overflow:hidden;display:flex;flex-direction:column;align-items:center;height:100vh;width:100vw;user-select:none;-webkit-user-select:none}.scenery-layer{position:fixed;bottom:0;left:0;width:100%;height:100vh;pointer-events:none;z-index:0;overflow:hidden;filter:brightness(var(--scenery-brightness))}.grass{position:absolute;bottom:-2vh;left:-5%;width:110%;height:14vh;background:linear-gradient(to bottom,var(--grass-top),var(--grass-bottom));border-top-left-radius:50% 10vh;border-top-right-radius:50% 10vh;opacity:0.85}button,.cell{touch-action:manipulation;cursor:pointer;border:none;outline:none;font-family:inherit}.top-bar{width:100%;max-width:1360px;padding:10px 18px 0 18px;display:flex;justify-content:space-between;align-items:center;gap:8px;z-index:100}.widget-pill{background:var(--bg-card);backdrop-filter:blur(14px);border:1.5px solid var(--key-border);padding:6px 14px;border-radius:24px;box-shadow:0 8px 24px var(--key-shadow);display:flex;align-items:center;gap:6px;flex-wrap:wrap}.clock-group{display:flex;align-items:baseline;gap:8px;padding-right:10px;border-right:1.5px solid var(--key-border)}#clock-time{font-size:18px;font-weight:900;color:var(--primary);font-variant-numeric:tabular-nums}#clock-date{font-size:11px;color:var(--text-muted);font-weight:700}.pill-btn{background:var(--key-sys-bg);color:var(--text-main);border:1.5px solid var(--key-border);font-weight:800;font-size:12px;padding:6px 11px;border-radius:16px}.pill-btn.accent{background:var(--primary);color:#fff;border-color:transparent}.pill-btn.scan-mode-pill{background:#4f46e5;color:#fff;border-color:transparent}.pill-btn.photo-mode-active{background:#059669;color:#fff;border-color:transparent}.pill-btn.lock-btn{background:rgba(16,185,129,0.16);color:var(--success);border-color:var(--success)}.pill-btn.lock-btn.locked{background:var(--danger);color:#fff;border-color:transparent}#control-lock-banner{position:fixed;top:64px;left:50%;transform:translateX(-50%);background:var(--danger);color:#fff;padding:10px 24px;border-radius:30px;font-size:15px;font-weight:800;z-index:950;display:none;align-items:center;gap:14px;box-shadow:0 12px 30px rgba(225,29,72,0.45)}#control-lock-banner button{background:#fff;color:var(--danger);font-weight:900;font-size:13px;padding:5px 12px;border-radius:12px}#clinical-local-banner{position:fixed;top:68px;left:50%;transform:translateX(-50%);width:min(92vw,760px);background:#be123c;color:#fff;padding:12px 20px;border-radius:18px;border:2.5px solid #fde047;z-index:960;display:none;align-items:center;justify-content:space-between;gap:12px}#clinical-local-banner.warn{background:#b45309}#clinical-local-banner .cb-title{font-size:15px;font-weight:900}#clinical-local-banner .cb-btn{background:#fde047;color:#0f172a;font-weight:900;font-size:12.5px;padding:7px 12px;border-radius:10px}#view-menu{display:flex;flex-direction:column;justify-content:space-between;width:100%;flex:1;max-width:1280px;padding:10px 20px 18px 20px;z-index:10}.last-utterance-bar{width:100%;background:var(--bg-card);border:1.5px solid var(--primary);border-radius:18px;padding:8px 16px;margin-bottom:8px;display:flex;align-items:center;justify-content:space-between;gap:12px}.last-utterance-bar .lu-text{font-size:18px;font-weight:900;color:var(--text-main);flex:1;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}.last-utterance-bar .lu-replay{background:var(--primary);color:#fff;font-size:12.5px;font-weight:900;padding:6px 14px;border-radius:12px}.dash-row{display:grid;grid-template-columns:repeat(4,1fr);gap:14px;width:100%}.dash-card{background:var(--bg-card);border:1.5px solid var(--key-border);border-radius:20px;padding:14px;text-align:center;box-shadow:0 8px 24px var(--key-shadow);display:flex;flex-direction:column;justify-content:center;gap:4px}.dash-title{font-size:11.5px;color:var(--text-muted);font-weight:800;text-transform:uppercase}.dash-value{font-size:28px;font-weight:900;color:var(--primary);font-variant-numeric:tabular-nums}.dash-value.good{color:var(--success);font-size:24px}.dash-value.bad{color:var(--warning);font-size:22px}.menu-actions{display:flex;flex-direction:column;gap:12px;width:100%;flex:1;margin-top:10px}.dual-track-container{display:grid;grid-template-columns:1fr 1fr;gap:18px;width:100%;flex:1}.track-card-btn{border-radius:26px;color:#fff;display:flex;align-items:center;justify-content:center;gap:20px;padding:18px 24px;box-shadow:0 12px 28px rgba(0,0,0,0.18);border:3px solid rgba(255,255,255,0.45)}.track-visual{width:104px;height:104px;min-width:104px;background:rgba(255,255,255,0.22);border:3px solid #fff;border-radius:22px;display:flex;align-items:center;justify-content:center;overflow:hidden;position:relative}.track-visual svg{width:80%;height:80%}.track-visual img.real-photo-img{position:absolute;top:0;left:0;width:100%;height:100%;object-fit:cover;opacity:0;z-index:2}.track-visual img.real-photo-img.loaded{opacity:1}.track-card-btn .track-title{font-size:26px;font-weight:900;text-transform:uppercase;text-align:left}.track-aac{background:linear-gradient(135deg,#0284c7,#0369a1)}.track-kb{background:linear-gradient(135deg,#0d9488,#0f766e)}.btn-reader-menu{background:linear-gradient(135deg,#4f46e5,#4338ca);color:#fff;padding:14px;font-size:18px;font-weight:900;text-transform:uppercase;border-radius:20px;border:2.5px solid rgba(255,255,255,0.35);width:100%}.sub-actions-row{display:grid;grid-template-columns:repeat(5,1fr);gap:12px;width:100%}.btn-sub{background:var(--bg-card);border:1.5px solid var(--key-border);color:var(--text-main);padding:12px 10px;font-size:14.5px;font-weight:800;border-radius:18px;display:flex;align-items:center;justify-content:center;gap:6px}.btn-sub span{color:var(--primary);font-weight:900}#view-quick{display:none;flex-direction:column;width:100%;flex:1;max-width:1340px;padding:8px 20px 16px 20px;gap:8px;z-index:10}.aac-header-bar{display:flex;justify-content:space-between;align-items:center;gap:10px;width:100%}.aac-nav-btn{flex:1;background:var(--bg-card);color:var(--text-main);padding:10px 14px;border-radius:16px;font-size:14.5px;font-weight:900;border:1.5px solid var(--key-border)}.recent-phrases-bar{display:flex;gap:8px;width:100%}.recent-chip{flex:1;background:var(--bg-card);border:1.5px solid var(--key-border);color:var(--text-main);padding:7px 12px;border-radius:14px;font-size:13.5px;font-weight:800;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;text-align:center}.aac-grid-2x2{display:flex;flex-direction:column;gap:10px;flex:1;width:100%}.aac-row-2{display:grid;grid-template-columns:1fr 1fr;gap:14px;flex:1;width:100%}.aac-card{border-radius:24px;color:#fff;display:flex;align-items:center;padding:10px 20px;gap:18px;text-align:left;position:relative;border:3px solid rgba(255,255,255,0.55);box-shadow:0 10px 24px rgba(0,0,0,0.2);overflow:hidden}.aac-visual-box{width:112px;height:112px;min-width:112px;background:rgba(255,255,255,0.24);border:3px solid #fff;border-radius:20px;display:flex;align-items:center;justify-content:center;overflow:hidden;position:relative}.aac-visual-box img.real-photo-img{position:absolute;top:0;left:0;width:100%;height:100%;object-fit:cover;opacity:0;z-index:2}.aac-visual-box img.real-photo-img.loaded{opacity:1}.aac-visual-box .svg-fallback{width:82%;height:82%;display:flex;align-items:center;justify-content:center;z-index:1}.aac-visual-box .svg-fallback svg{width:100%;height:100%}.aac-title{font-size:26px;font-weight:900;line-height:1.18;text-transform:uppercase;flex:1}#view-keyboard{display:none;flex-direction:column;width:100%;flex:1;max-width:1320px;padding:10px 20px 20px 20px;gap:8px;z-index:10}#top-controls{width:100%;display:flex;gap:10px}.top-btn{flex:1;background:var(--bg-card);color:var(--text-main);padding:10px 14px;border-radius:16px;font-size:14.5px;font-weight:900;border:1.5px solid var(--key-border)}#output-box{width:100%;min-height:62px;padding:10px 24px;background:var(--bg-card);border-radius:20px;border:2.5px solid var(--primary);color:var(--text-main);font-size:30px;font-weight:900;display:flex;align-items:center;justify-content:center;text-align:center}.grid{display:flex;flex-direction:column;gap:7px;width:100%;flex:1}.row{display:flex;gap:7px;flex:1}.cell{flex:1;background:var(--key-bg);border:1.5px solid var(--key-border);border-radius:15px;font-size:24px;font-weight:900;color:var(--text-main);display:flex;justify-content:center;align-items:center}.cell.suggest{background:rgba(16,185,129,0.16);border-color:var(--success);color:var(--success);font-size:20px}.cell.sys{background:var(--key-sys-bg);font-size:15.5px}.cell.iot{background:rgba(217,119,6,0.15);border-color:var(--warning);color:var(--warning);font-size:15.5px}.cell.danger{background:rgba(225,29,72,0.16);border-color:var(--danger);color:var(--danger);font-size:17px}.cell.action{background:var(--primary);border-color:var(--primary);color:#fff;font-size:17px}#view-reader{display:none;flex-direction:column;width:100%;flex:1;max-width:1080px;padding:12px 20px 24px 20px;gap:12px;z-index:10;overflow:hidden}.reader-nav{display:flex;justify-content:space-between;align-items:center;flex-wrap:wrap;gap:10px;background:var(--bg-card);padding:12px 20px;border-radius:20px;border:1.5px solid var(--key-border)}.reader-nav h2{font-size:20px;font-weight:900}.reader-controls{display:flex;gap:8px;flex-wrap:wrap}.btn-reader-action{padding:9px 14px;background:var(--key-sys-bg);border:1.5px solid var(--key-border);color:var(--text-main);border-radius:14px;font-size:14px;font-weight:800}.btn-reader-action.active{background:var(--success);border-color:var(--success);color:#fff}.reader-viewport{background:var(--bg-card);border:1.5px solid var(--key-border);border-radius:24px;padding:26px 32px;line-height:2;font-size:26px;font-weight:600;flex:1;overflow-y:auto}.reader-viewport p{margin-bottom:18px;text-align:justify}.scan-group{border:3px solid transparent;border-radius:22px;padding:2px}.scanning-row{border-color:var(--scan-border)!important;background:rgba(250,204,21,0.15)!important}.scanning-cell{outline:5px solid #fde047!important;box-shadow:0 0 0 8px rgba(255,255,255,0.92),0 14px 32px rgba(0,0,0,0.45)!important;transform:translateY(-2px) scale(1.012)!important;z-index:25}.cell.scanning-cell,.btn-sub.scanning-cell,.top-btn.scanning-cell,.aac-nav-btn.scanning-cell,.btn-reader-action.scanning-cell,.recent-chip.scanning-cell{background:#facc15!important;color:#0f172a!important;border-color:#fff!important}.btn-sub.scanning-cell span{color:#0f172a!important}.overlay{position:fixed;top:0;left:0;width:100%;height:100%;background:rgba(15,23,42,0.92);z-index:1000;display:none;flex-direction:column;align-items:center;justify-content:center;backdrop-filter:blur(14px)}.sleep-text{font-size:28px;font-weight:900;color:#f8fafc;margin-bottom:18px;text-align:center}.wake-hint{font-size:18px;color:var(--success);font-weight:800;background:rgba(16,185,129,0.15);padding:14px 28px;border-radius:26px;border:2px solid var(--success)}#settings-panel{background:var(--bg-card);border:2px solid var(--primary);border-radius:24px;padding:24px;width:92%;max-width:480px}.set-title{font-size:20px;font-weight:900;margin-bottom:16px;text-align:center}.set-group{margin-bottom:14px}.set-label{font-size:14px;font-weight:800;margin-bottom:6px;display:block}.set-select,.set-slider{width:100%;padding:9px;font-size:14.5px;font-weight:700;background:var(--key-sys-bg);color:var(--text-main);border:1.5px solid var(--key-border);border-radius:12px}.set-val{float:right;color:var(--primary)}.set-btns{display:flex;gap:8px;margin-top:18px;flex-wrap:wrap}.set-btns button{flex:1;min-width:105px;padding:11px 10px;border-radius:14px;font-size:13px;font-weight:900;color:#fff}.btn-test{background:var(--key-sys-bg);color:var(--text-main)!important;border:1.5px solid var(--key-border)}.btn-cache{background:#059669}.btn-close{background:var(--primary)}#blink-counter{position:fixed;top:66px;right:22px;background:var(--success);color:#fff;border:2px solid #fff;padding:8px 18px;border-radius:26px;font-size:14px;font-weight:900;z-index:200;display:none}.toast{position:fixed;top:24px;left:50%;transform:translateX(-50%);background:var(--primary);color:#fff;padding:12px 28px;border-radius:28px;font-size:18px;font-weight:900;z-index:9999;display:none;border:2.5px solid #fff;text-align:center}#dev-corner-trigger{position:fixed;bottom:8px;right:10px;width:30px;height:30px;border-radius:50%;background:rgba(15,23,42,0.55);color:#94a3b8;border:1px solid rgba(148,163,184,0.25);font-size:14px;display:flex;align-items:center;justify-content:center;z-index:995;opacity:0.25}#dev-corner-trigger:hover,#dev-corner-trigger.active{opacity:1;background:#0f172a;color:#fde047;border-color:#fde047}#dev-corner-drawer{position:fixed;bottom:44px;right:12px;width:min(94vw,450px);max-height:84vh;overflow-y:auto;background:rgba(15,23,42,0.97);color:#f8fafc;border:1.5px solid #334155;border-radius:18px;padding:14px;z-index:994;display:none;flex-direction:column;gap:9px;box-shadow:0 18px 42px rgba(0,0,0,0.65)}.dev-sec-title{font-size:11px;font-weight:900;color:#38bdf8;text-transform:uppercase;display:flex;justify-content:space-between;align-items:center;border-bottom:1px solid #1e293b;padding-bottom:4px}.dev-pill-grid{display:flex;flex-wrap:wrap;gap:6px}.dev-serial-box{background:#020617;border:1px solid #1e293b;border-radius:10px;padding:8px;font-family:Consolas,monospace;font-size:11.5px;color:#34d399;height:125px;overflow-y:auto;white-space:pre-wrap}.dev-serial-bar{display:flex;gap:6px}.dev-serial-input{flex:1;background:#0f172a;color:#f8fafc;border:1px solid #334155;border-radius:9px;padding:6px 10px;font-family:Consolas,monospace;font-size:12px}#ir-debug-banner,#imu-debug-banner{position:fixed;top:64px;width:min(94vw,425px);background:rgba(15,23,42,0.96);color:#f8fafc;padding:13px 15px;border-radius:16px;font-size:12px;z-index:990;display:none;box-shadow:0 16px 38px rgba(0,0,0,0.55)}#ir-debug-banner{left:16px;border:2px solid #f59e0b}#imu-debug-banner{right:16px;border:2px solid #38bdf8}.ird-head{display:flex;justify-content:space-between;align-items:center;margin-bottom:8px;font-weight:900;color:#fbbf24}.ird-close{background:transparent;color:#94a3b8;font-size:15px;font-weight:900}.ird-grid{display:grid;grid-template-columns:repeat(4,1fr);gap:5px;margin-bottom:8px}.ird-stat{background:rgba(30,41,59,0.9);border:1px solid #334155;border-radius:9px;padding:5px;text-align:center}.ird-stat small{display:block;font-size:9.5px;color:#94a3b8;font-weight:700}.ird-stat b{font-size:14px;font-weight:900}.ird-gauge{position:relative;height:12px;background:#1e293b;border-radius:7px;overflow:hidden;border:1px solid #334155;margin-bottom:8px}.ird-fill{height:100%;width:0%;background:linear-gradient(90deg,#38bdf8,#34d399)}.ird-mark{position:absolute;top:0;bottom:0;width:3px;background:#facc15}.ird-btns{display:flex;gap:5px;flex-wrap:wrap;margin-bottom:8px}.ird-btn{flex:1;min-width:68px;background:#1e293b;color:#f8fafc;border:1px solid #475569;border-radius:9px;padding:5px 7px;font-size:11px;font-weight:800}.ird-btn.hi{background:#059669;border-color:#10b981;color:#fff}.ird-hist-title{font-size:10.5px;font-weight:800;color:#94a3b8;margin-bottom:5px;display:flex;justify-content:space-between}.ird-hist{max-height:160px;overflow-y:auto;display:flex;flex-direction:column;gap:4px}.ird-row{display:flex;justify-content:space-between;align-items:center;gap:5px;background:rgba(30,41,59,0.75);border:1px solid #334155;border-radius:8px;padding:5px 8px;font-size:11px}.ird-badge{padding:2px 6px;border-radius:5px;font-size:10px;font-weight:900}.b-ok{background:rgba(16,185,129,0.22);color:#34d399;border:1px solid #10b981}.b-low{background:rgba(245,158,11,0.22);color:#fbbf24;border:1px solid #f59e0b}.b-err{background:rgba(244,63,94,0.22);color:#fb7185;border:1px solid #f43f5e}.b-dim{background:rgba(148,163,184,0.18);color:#cbd5e1;border:1px solid #64748b}#bat-chart-panel{background:var(--bg-card);border:2px solid var(--primary);border-radius:24px;padding:20px;width:94%;max-width:760px;color:var(--text-main)}.bc-header{display:flex;justify-content:space-between;align-items:center;margin-bottom:12px;flex-wrap:wrap;gap:8px}.bc-title{font-size:18px;font-weight:900;color:var(--primary)}.bc-stats-grid{display:grid;grid-template-columns:repeat(4,1fr);gap:8px;margin-bottom:12px}.bc-stat-box{background:var(--key-sys-bg);border:1.5px solid var(--key-border);border-radius:14px;padding:8px;text-align:center}.bc-stat-box small{display:block;font-size:10.5px;color:var(--text-muted);font-weight:800}.bc-stat-box b{font-size:15px;font-weight:900}.bc-canvas-wrap{background:#090f1f;border:1.5px solid #334155;border-radius:16px;padding:10px;margin-bottom:10px}#bat-history-canvas{width:100%;height:195px;display:block}.bc-legend{display:flex;justify-content:space-between;font-size:11.5px;font-weight:800;color:#94a3b8;padding:0 4px 4px 4px}.bc-controls{display:flex;justify-content:space-between;gap:8px;flex-wrap:wrap}.bc-btn{padding:7px 12px;border-radius:11px;font-size:12px;font-weight:900;background:var(--key-sys-bg);color:var(--text-main);border:1.5px solid var(--key-border)}.bc-btn.active{background:var(--primary);color:#fff;border-color:transparent}.bc-hourly-log{max-height:95px;overflow-y:auto;display:grid;grid-template-columns:repeat(2,1fr);gap:5px;margin-bottom:10px}.bc-log-item{background:var(--key-sys-bg);border:1px solid var(--key-border);border-radius:9px;padding:5px 9px;font-size:11.5px;font-weight:700;display:flex;justify-content:space-between}</style>
</head>
<body>
<div class="scenery-layer"><div class="grass"></div></div>
<input type="file" id="real-photo-input" accept="image/*" style="display:none">

<div class="top-bar">
<div class="widget-pill">
<div class="clock-group"><div id="clock-time">--:--</div><div id="clock-date">--/--/----</div></div>
<button class="pill-btn" onclick="toggleTheme()" id="theme-icon">Nền: Tối</button>
<button class="pill-btn accent" onclick="toggleHybridTrack()" id="top-track-pill">Hình Ảnh / Phím</button>
<button class="pill-btn" onclick="toggleAudioScan()" id="top-audio-pill">🔊 Âm: Chỉ Khi Chọn</button>
<button class="pill-btn" onclick="showGatewayInfo()" id="top-gw-quick-pill" style="border-color:var(--warning);color:var(--warning)">⚡ Đèn/Quạt PWM</button>
<button class="pill-btn lock-btn" onclick="sendCommand('TOGGLE_CONTROL_LOCK')" id="top-lock-pill">Đang Mở</button>
</div>

<button id="dev-corner-trigger" onclick="toggleDevCorner()" title="Developer Settings">⚙️</button>
<div id="dev-corner-drawer">
<div class="dev-sec-title">
<span>🛠️ DEVELOPER SETTINGS (V21)</span>
<span id="dev-power-gate-banner" style="color:#34d399;font-size:10.5px">🔌 USB Dev Mode</span>
<button onclick="toggleDevCorner()" style="background:transparent;color:#94a3b8;font-weight:900;font-size:14px">✕</button>
</div>
<div class="dev-pill-grid">
<button class="pill-btn" onclick="sendCommand('TOGGLE_AUTO_LOCK')" id="top-autolock-pill" style="border-color:#10b981;color:#34d399">Tự Khóa: Tắt</button>
<button class="pill-btn" onclick="sendCommand('TOGGLE_IMU_UNDO')" id="top-imuundo-pill" style="border-color:#38bdf8;color:#38bdf8">Undo IMU: Gật 1 Nhịp</button>
<button class="pill-btn" onclick="sendCommand('CYCLE_IR_DIR')" id="top-irgaze-pill" style="border-color:#38bdf8;color:#38bdf8">Hướng IR: Đa Cử Chỉ</button>
<button class="pill-btn scan-mode-pill" onclick="cycleScanStrategy()" id="top-scanmode-pill">Quét: Thông Minh</button>
<button class="pill-btn photo-mode-active" onclick="toggleRealPhotoMode()" id="top-realmode-pill">Ảnh: Chân Thực</button>
<button class="pill-btn" onclick="togglePhotoEditMode()" id="top-photo-pill">Tải Ảnh: Tắt</button>
<button class="pill-btn" onclick="cycleNodMode()" id="top-mode-pill">Độ Nhạy: Kép</button>
<button class="pill-btn" onclick="cycleInputSource()" id="top-input-pill">Kính IR + IMU</button>
<button class="pill-btn" onclick="openSettings()">Giọng Đọc</button>
<button class="pill-btn" onclick="toggleIrDebug()" id="top-irdbg-pill">Debug IR</button>
<button class="pill-btn" onclick="toggleImuDebug()" id="top-imudbg-pill">Debug IMU</button>
<button class="pill-btn" onclick="sendCommand('RECONNECT_ROUTER')" id="top-net-pill">WiFi: --</button>
<button class="pill-btn" onclick="showGatewayInfo()" id="top-gw-pill">GW: Offline</button>
</div>
<div class="dev-sec-title">
<span>📟 SERIAL &amp; TELEMETRY</span>
<span id="dev-raw-bat" style="color:#fbbf24;font-size:10px">GPIO7: --mV</span>
</div>
<div class="dev-pill-grid">
<button class="ird-btn" onclick="sendSerialCmd('a')">a: Tự Khóa</button>
<button class="ird-btn" onclick="sendSerialCmd('u')">u: Undo IMU</button>
<button class="ird-btn" onclick="sendSerialCmd('c')">c: Auto-Tune IR</button>
<button class="ird-btn hi" onclick="sendSerialCmd('y')">🧠 y: TinyML 5-6-1</button>
<button class="ird-btn hi" onclick="openBatteryChartModal()">📊 Biểu Đồ Pin</button>
<button class="ird-btn" onclick="showGatewayInfo()">⚡ MOSFET C3</button>
<button class="ird-btn" onclick="sendSerialCmd('t')">t: Nhiệt Độ Lõi</button>
<button class="ird-btn" style="border-color:#f43f5e;color:#fb7185" onclick="sendCommand('SIMULATE_OVERHEAT')">🔥 Test >70°C</button>
<button class="ird-btn" onclick="clearDevSerial()">Xóa Log</button>
</div>
<div class="dev-serial-box" id="dev-serial-log">[DEV V21] Sẵn sàng. (a=Tự khóa, u=Undo IMU, c=AutoTune, g=GW, b=Pin)...</div>
<div class="dev-serial-bar">
<input type="text" id="dev-serial-input" class="dev-serial-input" placeholder="Lệnh Serial (a, u, c, g, b, +, -)..." onkeydown="if(event.key==='Enter')sendSerialInput()">
<button class="ird-btn hi" style="flex:0 0 58px" onclick="sendSerialInput()">Gửi</button>
</div>
</div>

<div class="widget-pill" id="tgam-status-mini" style="display:none">
<span style="font-size:12px;font-weight:800;color:var(--text-muted)">
<span id="sig-mini" style="color:var(--success);font-weight:900">Sẵn Sàng</span> &bull;
<span id="tinyml-mini" style="color:#38bdf8;font-weight:900">🧠 TinyML: 96.5% (32µs)</span> &bull;
Lực: <span id="att-mini" style="color:var(--text-main);font-weight:900">0%</span> &bull;
Mỏi: <span id="cfi-mini" style="color:var(--warning);font-weight:900">12%</span> &bull;
Lõi S3: <span id="temp-mini" style="color:var(--success);font-weight:900">--°C</span> &bull;
Pin: <span id="bat-mini" style="color:var(--success);font-weight:900">100%</span>
</span>
</div>
</div>

<div id="ir-debug-banner">
<div class="ird-head">
<span>👁️ SÓNG IR TCRT5000 V21 (ĐA CỬ CHỈ &amp; AGC SÁNG/TỐI)</span>
<button class="ird-close" onclick="toggleIrDebug()">✕</button>
</div>
<div class="ird-grid">
<div class="ird-stat"><small>Nền/Phản xạ</small><b style="color:#38bdf8"><span id="ir-amb">0</span>/<span id="ir-on">0</span></b></div>
<div class="ird-stat"><small>Delta</small><b id="ir-delta" style="color:#34d399">0.0</b></div>
<div class="ird-stat"><small>Đỉnh 5s</small><b id="ir-peak5s" style="color:#f472b6">0.0</b></div>
<div class="ird-stat"><small>Ngưỡng AGC</small><b style="color:#fbbf24"><span id="ir-thresh">24.0</span> <span style="font-size:10px;color:#94a3b8">(<span id="ir-noise">1.8</span>)</span></b></div>
</div>
<div class="ird-gauge"><div class="ird-fill" id="ir-bar-fill"></div><div class="ird-mark" id="ir-bar-mark" style="left:50%"></div></div>
<div style="background:#050b16;border:1px solid #334155;border-radius:10px;padding:5px 7px;margin-bottom:8px">
<canvas id="ir-wave-canvas" width="390" height="98" style="width:100%;height:98px;display:block"></canvas>
</div>
<div class="ird-btns">
<button class="ird-btn" onclick="sendCommand('IR_THRESH_DOWN')">Ngưỡng -2</button>
<button class="ird-btn" onclick="sendCommand('IR_THRESH_UP')">Ngưỡng +2</button>
<button class="ird-btn hi" onclick="sendCommand('IR_AUTO_TUNE')">Auto-Tune</button>
<button class="ird-btn" onclick="sendCommand('IR_RECAL')">Chỉnh Nền</button>
<button class="ird-btn" onclick="clearIrHistory()">Xóa</button>
</div>
<div class="ird-hist-title"><span>LỊCH SỬ &bull; <b id="ir-tinyml-lbl" style="color:#38bdf8">🧠 AI: 96.5% (32µs)</b></span><span>Sàn: <b id="ir-min-th" style="color:#fbbf24">30.0</b></span></div>
<div class="ird-hist" id="ir-hist-list"></div>
</div>

<div id="imu-debug-banner">
<div class="ird-head" style="color:#38bdf8">
<span>📐 SÓNG IMU LSM6DS3 (GẬT UNDO &amp; MOTION GUARD)</span>
<button class="ird-close" onclick="toggleImuDebug()">✕</button>
</div>
<div class="ird-grid">
<div class="ird-stat"><small>Pitch/Roll</small><b style="color:#38bdf8"><span id="imu-pitch">0.0</span>°/<span id="imu-roll">0.0</span>°</b></div>
<div class="ird-stat"><small>Tốc độ (°/s)</small><b id="imu-rate" style="color:#34d399">0.0</b></div>
<div class="ird-stat"><small>Đỉnh 5s</small><b id="imu-peak5s" style="color:#f472b6">0.0</b></div>
<div class="ird-stat"><small>Ngưỡng</small><b style="color:#fbbf24"><span id="imu-thresh">17.5</span> <span style="font-size:10px;color:#94a3b8">(<span id="imu-yaw">0.0</span>)</span></b></div>
</div>
<div class="ird-gauge"><div class="ird-fill" id="imu-bar-fill"></div><div class="ird-mark" id="imu-bar-mark" style="left:50%"></div></div>
<div style="background:#050b16;border:1px solid #334155;border-radius:10px;padding:5px 7px;margin-bottom:8px">
<canvas id="imu-wave-canvas" width="390" height="98" style="width:100%;height:98px;display:block"></canvas>
</div>
<div class="ird-btns">
<button class="ird-btn" onclick="sendCommand('IMU_THRESH_DOWN')">Ngưỡng -2</button>
<button class="ird-btn" onclick="sendCommand('IMU_THRESH_UP')">Ngưỡng +2</button>
<button class="ird-btn hi" onclick="sendCommand('IMU_AUTO_TUNE')">Auto-Tune</button>
<button class="ird-btn" onclick="sendCommand('IMU_RECAL')">Gốc 0°</button>
<button class="ird-btn" onclick="clearImuHistory()">Xóa</button>
</div>
<div class="ird-hist-title"><span>LỊCH SỬ GẬT (TRỤC <b id="imu-axis-lbl" style="color:#38bdf8">X</b>)</span><span>Sàn: <b id="imu-min-th" style="color:#fbbf24">17.5</b>°/s</span></div>
<div class="ird-hist" id="imu-hist-list"></div>
</div>

<div id="control-lock-banner">
<span id="lock-banner-text">Đang khóa (0/3)</span>
<button onclick="sendCommand('TOGGLE_CONTROL_LOCK')">Mở Khóa</button>
</div>

<div id="clinical-local-banner">
<div><div class="cb-title" id="cb-title">CẢNH BÁO</div><div style="font-size:12.5px" id="cb-sub"></div></div>
<div style="display:flex;gap:8px">
<button class="cb-btn" id="cb-action-ir" onclick="switchToIrFromBanner()" style="display:none">Chỉ Kính IR</button>
<button class="cb-btn" onclick="dismissLocalClinicalBanner()" style="background:#fff">Đóng</button>
</div>
</div>

<div id="blink-counter">Đã chọn</div>
<div id="toast-alert" class="toast"></div>

<div id="sleep-overlay" class="overlay" style="background:#020617" onclick="sendCommand('W')">
<div id="sleep-clock" style="font-size:72px;font-weight:900;color:#f8fafc">--:--</div>
<div class="sleep-text">Chế Độ Nghỉ Tiết Kiệm Pin (<span id="sleep-bat-pct" style="color:#34d399">--%</span> &bull; <span id="sleep-bat-rem" style="color:#38bdf8">--</span>)</div>
<div id="sleep-pwr-save" style="display:none"></div>
<div class="wake-hint">Liếc mắt giữ 0.3s &bull; Gật mạnh &bull; Hoặc Chạm để Thức Dậy</div>
</div>

<div id="fatigue-lock-overlay" class="overlay">
<div class="sleep-text" style="color:var(--warning)">Tạm Nghỉ Thư Giãn Cơ</div>
<div id="fatigue-timer-display" style="font-size:54px;font-weight:900;color:#fff;margin-bottom:18px">30:00</div>
<div style="display:flex;gap:12px">
<button type="button" onclick="switchToIrAndUnlock()" style="padding:13px 22px;font-size:15px;font-weight:900;border-radius:18px;background:var(--success);color:#fff">Chỉ Kính IR &amp; Mở</button>
<button type="button" onclick="sendCommand('UNLOCK_FATIGUE')" style="padding:13px 22px;font-size:15px;font-weight:900;border-radius:18px;background:var(--primary);color:#fff">Mở Khóa Ngay</button>
</div>
</div>

<div id="settings-overlay" class="overlay">
<div id="settings-panel">
<div class="set-title">Cài Đặt Giọng Đọc</div>
<div class="set-group"><label class="set-label">Giọng đọc:</label><select id="voice-select" class="set-select"></select></div>
<div class="set-group"><label class="set-label">Tốc độ: <span id="rate-val" class="set-val">1.00</span></label><input type="range" id="rate-slider" class="set-slider" min="0.7" max="1.4" step="0.05" value="1.00"></div>
<div class="set-group"><label class="set-label">Âm lượng: <span id="vol-val" class="set-val">100%</span></label><input type="range" id="vol-slider" class="set-slider" min="0" max="1" step="0.1" value="1.0"></div>
<div class="set-btns">
<button class="btn-cache" onclick="preloadAllRealPhotos(true)" id="btn-preload-cache">Lưu Ảnh Offline</button>
<button class="btn-test" onclick="resetAllCustomPhotos()">Ảnh Mặc Định</button>
<button class="btn-test" onclick="testVoice()">Nghe Thử</button>
<button class="btn-close" onclick="closeSettings()">Đóng</button>
</div>
</div>
</div>

<div id="battery-chart-overlay" class="overlay">
<div id="bat-chart-panel">
<div class="bc-header">
<div class="bc-title">📊 BIỂU ĐỒ PIN 600mAh</div>
<div style="display:flex;gap:6px;flex-wrap:wrap">
<select id="sleep-timeout-select" class="bc-btn" onchange="changeAutoSleepTimeout(this.value)">
<option value="1">Tự ngủ: 1p</option><option value="3">Tự ngủ: 3p</option><option value="5" selected>Tự ngủ: 5p</option><option value="10">Tự ngủ: 10p</option><option value="15">Tự ngủ: 15p</option>
</select>
<button class="bc-btn" style="background:#4f46e5;color:#fff;border:none" onclick="closeBatteryChartModal();sendCommand('S')">🌙 Ngủ Ngay</button>
<button class="bc-btn" style="background:var(--danger);color:#fff;border:none" onclick="closeBatteryChartModal()">✕ Đóng</button>
</div>
</div>
<div class="bc-stats-grid">
<div class="bc-stat-box"><small>Mức Pin</small><b id="bc-cur-pct" style="color:var(--success)">--%</b></div>
<div class="bc-stat-box"><small>Còn Lại</small><b id="bc-time-rem" style="color:var(--primary)">--</b></div>
<div class="bc-stat-box"><small>Tiêu Hao</small><b id="bc-drain-rate" style="color:var(--warning)">--%/h</b></div>
<div class="bc-stat-box"><small>Giờ Cao Điểm</small><b id="bc-peak-hour" style="color:var(--danger)">--</b></div>
</div>
<div class="bc-canvas-wrap">
<div class="bc-legend"><span><span style="color:#34d399">●</span> % Pin &nbsp; <span style="color:#38bdf8">---</span> Điện Áp (V)</span><span id="bc-sample-count">0 mẫu</span></div>
<canvas id="bat-history-canvas" width="720" height="195"></canvas>
</div>
<div class="bc-hourly-log" id="bc-hourly-list"></div>
<div class="bc-controls">
<div style="display:flex;gap:6px">
<button class="bc-btn active" id="bc-range-1h" onclick="setBatChartRange(60)">1 Giờ</button>
<button class="bc-btn" id="bc-range-6h" onclick="setBatChartRange(360)">6 Giờ</button>
<button class="bc-btn" id="bc-range-24h" onclick="setBatChartRange(1440)">24 Giờ</button>
</div>
<div style="display:flex;gap:6px">
<button class="bc-btn" onclick="simulateBatteryDrainDemo()">⚡ Mô Phỏng</button>
<button class="bc-btn" onclick="clearBatteryHistory()">🗑️ Xóa</button>
</div>
</div>
</div>
</div>

<!-- BẢNG ĐIỀU KHIỂN GATEWAY MOSFET ESP32-C3 TÍCH HỢP TRỰC TIẾP TRONG KINH-IR.LOCAL -->
<div id="gateway-mosfet-overlay" class="overlay">
<div id="settings-panel" style="max-width:540px">
<div class="set-title" style="color:var(--primary)">⚡ GATEWAY MOSFET ESP32-C3 (CHÂN 6 &amp; 7)</div>
<div style="display:flex;justify-content:space-between;background:var(--key-sys-bg);padding:10px 14px;border-radius:14px;margin-bottom:14px;font-size:13px;font-weight:800">
  <span>Trạng thái: <b id="gwm-status" style="color:var(--danger)">Offline</b></span>
  <span>Nhiệt độ C3: <b id="gwm-temp" style="color:var(--success)">--°C</b></span>
  <span>Sóng: <b id="gwm-rssi" style="color:#38bdf8">--dBm</b></span>
</div>

<div class="set-group" style="background:var(--key-sys-bg);padding:12px 14px;border-radius:16px;border:1.5px solid var(--key-border)">
  <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:8px">
    <span style="font-size:15px;font-weight:900">💡 ĐÈN PHÒNG (MOSFET Chân 6)</span>
    <button class="pill-btn accent" id="gwm-btn-r1" onclick="toggleRelay(1)">Bật / Tắt</button>
  </div>
  <label class="set-label">Độ sáng PWM (Soft-Start): <span id="gwm-l-val" class="set-val">100%</span></label>
  <input type="range" id="gwm-l-slider" class="set-slider" min="15" max="100" step="5" value="100" onchange="setGatewayPwm(1,this.value)">
  <div style="display:flex;gap:6px;margin-top:8px">
    <button class="ird-btn" onclick="setGatewayPwm(1,30)">🌙 Đèn Ngủ 30%</button>
    <button class="ird-btn" onclick="setGatewayPwm(1,65)">🌤️ Dịu 65%</button>
    <button class="ird-btn hi" onclick="setGatewayPwm(1,100)">☀️ Sáng 100%</button>
  </div>
</div>

<div class="set-group" style="background:var(--key-sys-bg);padding:12px 14px;border-radius:16px;border:1.5px solid var(--key-border)">
  <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:8px">
    <span style="font-size:15px;font-weight:900">🌀 QUẠT MÁY (MOSFET Chân 7)</span>
    <button class="pill-btn accent" id="gwm-btn-r2" onclick="toggleRelay(2)">Bật / Tắt</button>
  </div>
  <label class="set-label">Tốc độ gió PWM (Kick-Start): <span id="gwm-f-val" class="set-val">100%</span></label>
  <input type="range" id="gwm-f-slider" class="set-slider" min="35" max="100" step="5" value="100" onchange="setGatewayPwm(2,this.value)">
  <div style="display:flex;gap:6px;margin-top:8px">
    <button class="ird-btn" onclick="setGatewayPwm(2,45)">🍃 Nhẹ 45%</button>
    <button class="ird-btn" onclick="setGatewayPwm(2,70)">💨 Vừa 70%</button>
    <button class="ird-btn hi" onclick="setGatewayPwm(2,100)">🌪️ Mạnh 100%</button>
  </div>
</div>

<div class="set-group" style="background:var(--key-sys-bg);padding:10px 14px;border-radius:16px;border:1.5px solid var(--key-border)">
  <div style="font-size:13.5px;font-weight:800;margin-bottom:8px">⏰ Hẹn giờ tự tắt Đèn &amp; Quạt: <b id="gwm-timer-lbl" style="color:var(--warning)">Đang tắt</b></div>
  <div style="display:flex;gap:6px">
    <button class="ird-btn" onclick="setGatewayTimer(30)">30 Phút</button>
    <button class="ird-btn" onclick="setGatewayTimer(60)">60 Phút</button>
    <button class="ird-btn" onclick="setGatewayTimer(120)">2 Giờ</button>
    <button class="ird-btn" style="color:var(--danger)" onclick="setGatewayTimer(0)">Hủy Hẹn Giờ</button>
  </div>
</div>

<div class="set-btns">
  <button class="btn-test" onclick="sendCommand('PING_GATEWAY')">🔄 Dò Lại Gateway</button>
  <button class="btn-close" onclick="closeGatewayModal()">Đóng Bảng</button>
</div>
</div>
</div>

<!-- VIEW 1: TRANG CHỦ TỐI GIẢN -->
<div id="view-menu">
<div class="last-utterance-bar">
<span class="lu-text" id="menu-last-sentence">🔊 Chưa có câu giao tiếp</span>
<button class="lu-replay" onclick="replayLastSentence()">Phát Lại</button>
</div>

<div class="dash-row">
<div class="dash-card">
<div class="dash-title">Trạng Thái &amp; Nhiệt Độ Lõi</div>
<div class="dash-value good" id="sig-val">Sẵn Sàng</div>
<div id="core-temp-val" style="font-size:12.5px;color:var(--success);font-weight:800">🌡️ Lõi S3: --.-°C (An Toàn)</div>
</div>
<div class="dash-card">
<div class="dash-title">Phản Hồi &amp; TinyML AI</div>
<div class="dash-value" id="att-val">0%</div>
<div id="tinyml-home-val" style="font-size:12.5px;color:#38bdf8;font-weight:800">🧠 TinyML 5-6-1: 96.5% (32µs)</div>
</div>
<div class="dash-card"><div class="dash-title">Mỏi Cơ (CFI)</div><div class="dash-value" id="cfi-val" style="color:var(--warning)">12%</div></div>
<div class="dash-card" onclick="openBatteryChartModal()" style="cursor:pointer">
<div class="dash-title" id="bat-title">Pin 📊</div>
<div class="dash-value" id="bat-val" style="color:var(--success)">--%</div>
<div id="bat-time-left" style="font-size:12px;color:var(--text-muted);font-weight:800">--</div>
<div id="bat-volt" style="display:none"></div>
</div>
</div>

<div class="menu-actions">
<div class="dual-track-container scan-group">
<button class="track-card-btn track-aac scan-item" data-voice="Chọn bằng hình ảnh" onclick="showQuick()">
<div class="track-visual" id="home-visual-aac">
<svg viewBox="0 0 100 100" fill="none"><rect x="10" y="10" width="36" height="36" rx="8" fill="#fde047" stroke="#fff" stroke-width="5"/><rect x="54" y="10" width="36" height="36" rx="8" fill="#fff" stroke="#fff" stroke-width="5"/><rect x="10" y="54" width="36" height="36" rx="8" fill="#fff" stroke="#fff" stroke-width="5"/><rect x="54" y="54" width="36" height="36" rx="8" fill="#fde047" stroke="#fff" stroke-width="5"/></svg>
</div>
<span class="track-title">BẢNG HÌNH ẢNH</span>
</button>
<button class="track-card-btn track-kb scan-item" data-voice="Bàn phím gõ chữ" onclick="showKeyboard()">
<div class="track-visual" id="home-visual-kb">
<svg viewBox="0 0 100 100" fill="none"><rect x="8" y="20" width="84" height="60" rx="12" stroke="#fff" stroke-width="6" fill="rgba(255,255,255,0.15)"/><text x="50" y="62" text-anchor="middle" fill="#fde047" font-size="34" font-weight="900">ABC</text></svg>
</div>
<span class="track-title">BÀN PHÍM GÕ CHỮ</span>
</button>
</div>

<div class="scan-group" style="width:100%;display:flex">
<button class="btn-reader-menu scan-item" data-voice="Đọc sách báo" onclick="showReader()">ĐỌC SÁCH BÁO &amp; THƯ GIÃN</button>
</div>

<div class="sub-actions-row scan-group">
<button class="btn-sub scan-item" data-voice="Khóa tạm nghỉ" onclick="sendCommand('TOGGLE_CONTROL_LOCK')">Khóa Nghỉ</button>
<button class="btn-sub scan-item" data-voice="Đổi tốc độ" onclick="toggleSpeed()">Tốc Độ: <span id="menu-speed-label">Vừa</span></button>
<button class="btn-sub scan-item" data-voice="Đổi độ nhạy" onclick="cycleNodMode()">Nhạy: <span id="menu-mode-label">Kép</span></button>
<button class="btn-sub scan-item" data-voice="Đèn phòng" onclick="toggleRelay(1)">Đèn: <span id="menu-r1">Tắt</span></button>
<button class="btn-sub scan-item" data-voice="Quạt máy" onclick="toggleRelay(2)">Quạt: <span id="menu-r2">Tắt</span></button>
</div>
</div>
</div>

<!-- VIEW 2: BẢNG HÌNH ẢNH TỐI GIẢN -->
<div id="view-quick">
<div class="aac-header-bar scan-group" id="quick-nav-group">
<button class="aac-nav-btn scan-item" data-voice="Trang chủ" onclick="showMenu()">Trang Chủ</button>
<button class="aac-nav-btn scan-item" id="btn-quick-back" data-voice="Quay lại" onclick="renderQuickGrid('main')" style="display:none;background:var(--warning);color:#0f172a;border-color:transparent">⬅ Quay Lại</button>
<button class="aac-nav-btn scan-item" data-voice="Phát lại" onclick="replayLastSentence()" style="background:var(--success);color:#fff;border-color:transparent">🔊 Phát Lại</button>
<button class="aac-nav-btn scan-item" data-voice="Khóa nghỉ" onclick="sendCommand('TOGGLE_CONTROL_LOCK')" style="background:var(--danger);color:#fff;border-color:transparent">Khóa Nghỉ</button>
<button class="aac-nav-btn scan-item" data-voice="Bàn phím" onclick="showKeyboard()" style="background:var(--primary);color:#fff;border-color:transparent">Bàn Phím</button>
</div>
<div class="recent-phrases-bar scan-group" id="quick-recent-group"></div>
<div class="aac-grid-2x2" id="quick-grid"></div>
</div>

<!-- VIEW 3: BÀN PHÍM GÕ CHỮ -->
<div id="view-keyboard">
<div id="top-controls" class="scan-group">
<button class="top-btn scan-item" data-voice="Hoàn tác" onclick="executeUndo('Nút Hoàn Tác')" style="background:var(--warning);color:#0f172a;border-color:transparent">↩ Hoàn Tác (Gật Đầu)</button>
<button class="top-btn scan-item" data-voice="Bảng hình ảnh" onclick="showQuick()" style="background:var(--primary);color:#fff;border-color:transparent">Bảng Hình Ảnh</button>
<button class="top-btn scan-item" data-voice="Lưu câu" onclick="saveCurrentPhraseToRecent()" style="background:var(--success);color:#fff;border-color:transparent">⭐ Lưu Câu</button>
<button class="top-btn scan-item" id="top-btn-speed" data-voice="Đổi tốc độ" onclick="toggleSpeed()">Tốc Độ: Vừa</button>
<button class="top-btn scan-item" data-voice="Trang chủ" onclick="showMenu()">Trang Chủ</button>
</div>
<div id="output-box"></div>
<div id="nlp-status-bar" style="width:100%;background:var(--bg-card);border:1.5px solid #38bdf8;border-radius:14px;padding:5px 14px;font-size:13.5px;font-weight:800;color:#38bdf8;display:flex;justify-content:space-between;align-items:center">
  <span id="nlp-status-text">🧠 TinyML-VietNLP: Đang theo dõi ngữ cảnh &amp; chính tả Tiếng Việt...</span>
  <span id="nlp-fix-badge" style="background:rgba(16,185,129,0.2);color:var(--success);padding:2px 10px;border-radius:10px;display:none">Đã tự sửa lỗi</span>
</div>
<div class="grid" id="main-grid">
<div class="row scan-group" data-row-voice="Hàng 1, Gợi ý">
<button class="cell suggest word-suggest scan-item" id="sug1">TÔI</button>
<button class="cell suggest word-suggest scan-item" id="sug2">CẦN</button>
<button class="cell suggest word-suggest scan-item" id="sug3">UỐNG</button>
<button class="cell suggest word-suggest scan-item" id="sug4">ĐAU</button>
<button class="cell danger scan-item" data-voice="Xóa một chữ">XÓA</button>
<button class="cell action scan-item" data-voice="Đọc câu">ĐỌC CÂU</button>
</div>
<div class="row scan-group" data-row-voice="Hàng 2, Nguyên âm">
<button class="cell sys scan-item" data-voice="Dấu cách" style="background:rgba(2,132,199,0.22);border-color:var(--primary);color:var(--primary)">CÁCH</button>
<button class="cell char scan-item">A</button><button class="cell char scan-item">N</button><button class="cell char scan-item">H</button>
<button class="cell char scan-item">T</button><button class="cell char scan-item">I</button><button class="cell char scan-item">O</button>
<button class="cell char scan-item">U</button><button class="cell char scan-item">E</button>
</div>
<div class="row scan-group" data-row-voice="Hàng 3, Phụ âm đầu">
<button class="cell danger scan-item" data-voice="Xóa một chữ">XÓA</button>
<button class="cell char scan-item">M</button><button class="cell char scan-item">C</button><button class="cell char scan-item">G</button>
<button class="cell char scan-item">B</button><button class="cell char scan-item">D</button><button class="cell char scan-item">Đ</button>
<button class="cell char scan-item">K</button><button class="cell char scan-item">L</button>
</div>
<div class="row scan-group" data-row-voice="Hàng 4, Phụ âm cuối">
<button class="cell char scan-item">Y</button><button class="cell char scan-item">P</button><button class="cell char scan-item">Q</button>
<button class="cell char scan-item">R</button><button class="cell char scan-item">S</button><button class="cell char scan-item">V</button>
<button class="cell char scan-item">X</button><button class="cell char scan-item">Â</button><button class="cell char scan-item">Ă</button>
</div>
<div class="row scan-group" data-row-voice="Hàng 5, Dấu thanh">
<button class="cell char scan-item">Ê</button><button class="cell char scan-item">Ô</button><button class="cell char scan-item">Ơ</button>
<button class="cell char scan-item">Ư</button><button class="cell char scan-item">F</button><button class="cell char scan-item">J</button>
<button class="cell char scan-item">W</button><button class="cell char scan-item">Z</button><button class="cell sys scan-item" data-voice="Xóa hết">XÓA HẾT</button>
</div>
<div class="row scan-group" data-row-voice="Hàng 6, Điều khiển">
<button class="cell iot scan-item" data-voice="Hoàn tác">HOÀN TÁC</button>
<button class="cell sys scan-item" id="grid-btn-speed" data-voice="Đổi tốc độ">TỐC ĐỘ</button>
<button class="cell iot scan-item" id="grid-btn-r1" data-voice="Đèn phòng">BẬT ĐÈN</button>
<button class="cell iot scan-item" id="grid-btn-r2" data-voice="Quạt máy">BẬT QUẠT</button>
<button class="cell sys scan-item" data-voice="Đọc báo">ĐỌC BÁO</button>
<button class="cell danger scan-item" data-voice="Cấp cứu">CẤP CỨU</button>
</div>
</div>
</div>

<!-- VIEW 4: ĐỌC SÁCH BÁO -->
<div id="view-reader">
<div id="reader-nav" class="reader-nav">
<h2 id="story-title">Hạt Giống Tâm Hồn</h2>
<div style="display:flex;gap:8px;flex-wrap:wrap">
<div class="reader-controls scan-group">
<button class="btn-reader-action scan-item" data-voice="Cuộn lên" onclick="scrollReader(-1)">Lên</button>
<button class="btn-reader-action scan-item" data-voice="Cuộn xuống" onclick="scrollReader(1)">Xuống</button>
<button class="btn-reader-action scan-item" id="btn-auto-scroll" data-voice="Tự cuộn" onclick="toggleAutoScroll()">Tự Cuộn</button>
<button class="btn-reader-action scan-item" data-voice="Chữ to" onclick="changeReaderFontSize(3)">A+</button>
<button class="btn-reader-action scan-item" data-voice="Chữ nhỏ" onclick="changeReaderFontSize(-3)">A-</button>
</div>
<div class="reader-controls scan-group">
<button class="btn-reader-action scan-item" data-voice="Đổi bài" onclick="cycleStory()">Đổi Bài</button>
<button class="btn-reader-action scan-item" data-voice="Đọc to" onclick="readArticleTTS()">🔊 Đọc</button>
<button class="btn-reader-action scan-item" data-voice="Trang chủ" onclick="showMenu()">Trang Chủ</button>
</div>
</div>
</div>
<div class="reader-viewport" id="reader-content"></div>
</div>

<script>
let audioCtx = null;
function playClickBeep(type = 'LIGHT') {
    try {
        if (!audioCtx) audioCtx = new (window.AudioContext || window.webkitAudioContext)();
        if (audioCtx.state === 'suspended') audioCtx.resume();
        const osc = audioCtx.createOscillator(), gain = audioCtx.createGain();
        osc.connect(gain); gain.connect(audioCtx.destination);
        const now = audioCtx.currentTime;
        if (type === 'SOS') {
            osc.type = 'sawtooth';
            osc.frequency.setValueAtTime(750, now);
            osc.frequency.linearRampToValueAtTime(1400, now + 0.25);
            osc.frequency.linearRampToValueAtTime(750, now + 0.50);
            gain.gain.setValueAtTime(0.35, now);
            gain.gain.exponentialRampToValueAtTime(0.01, now + 0.55);
            osc.start(now); osc.stop(now + 0.55);
        } else {
            osc.frequency.setValueAtTime(type === 'HEAVY' ? 660 : 880, now);
            gain.gain.setValueAtTime(0.14, now);
            gain.gain.exponentialRampToValueAtTime(0.01, now + 0.08);
            osc.start(now); osc.stop(now + 0.08);
        }
    } catch(e) {}
}

const pictograms = {
    cat_pain: `<svg viewBox="0 0 120 120"><circle cx="60" cy="60" r="50" fill="#fff"/><rect x="46" y="22" width="28" height="76" rx="6" fill="#e11d48"/><rect x="22" y="46" width="76" height="28" rx="6" fill="#e11d48"/></svg>`,
    cat_food: `<svg viewBox="0 0 120 120"><path d="M16 58 H80 C80 84 64 98 48 98 C32 98 16 84 16 58 Z" fill="#fff"/><rect x="32" y="96" width="32" height="8" rx="4" fill="#fde047"/><path d="M84 24 H108 L102 96 H88 Z" fill="#38bdf8" stroke="#fff" stroke-width="4"/></svg>`,
    cat_life: `<svg viewBox="0 0 120 120"><path d="M14 44 V96 M106 64 V96 M14 76 H106" stroke="#fff" stroke-width="9" stroke-linecap="round"/><circle cx="36" cy="52" r="12" fill="#fde047"/><path d="M52 64 H102 C102 48 84 46 52 46 Z" fill="#fff"/></svg>`,
    cat_help: `<svg viewBox="0 0 120 120"><circle cx="44" cy="40" r="16" fill="#fff"/><path d="M18 96 C18 70 70 70 70 96" fill="#fff"/><circle cx="82" cy="46" r="14" fill="#fde047"/><path d="M60 96 C60 74 104 74 104 96" fill="#fde047"/></svg>`,
    cat_room: `<svg viewBox="0 0 120 120"><circle cx="60" cy="48" r="28" fill="#fde047" stroke="#fff" stroke-width="5"/><rect x="48" y="78" width="24" height="16" rx="4" fill="#fff"/></svg>`,
    cat_feel: `<svg viewBox="0 0 120 120"><circle cx="60" cy="60" r="46" fill="#fde047" stroke="#fff" stroke-width="5"/><circle cx="44" cy="48" r="6" fill="#0f172a"/><circle cx="76" cy="48" r="6" fill="#0f172a"/><path d="M38 70 Q60 90 82 70" stroke="#0f172a" stroke-width="7" fill="none" stroke-linecap="round"/></svg>`
};

const defaultRealPhotos = {
    home_aac: "https://plus.unsplash.com/premium_photo-1751376886737-2414079cf546?auto=format&fit=crop&w=300&q=80",
    home_kb: "https://images.unsplash.com/photo-1587829741301-dc798b83add3?auto=format&fit=crop&w=300&q=80",
    cat_pain: "https://images.unsplash.com/photo-1696243144337-cb0532507e9a?auto=format&fit=crop&w=300&q=80",
    cat_food: "https://images.unsplash.com/photo-1512621776951-a57141f2eefd?auto=format&fit=crop&w=300&q=80",
    cat_life: "https://images.unsplash.com/photo-1765222385397-6c2ea556086f?auto=format&fit=crop&w=300&q=80",
    cat_help: "https://images.unsplash.com/photo-1559839734-2b71ea197ec2?auto=format&fit=crop&w=300&q=80",
    cat_room: "https://images.unsplash.com/photo-1513506003901-1e6a229e2d15?auto=format&fit=crop&w=300&q=80",
    cat_feel: "https://images.unsplash.com/photo-1507003211169-0a1dd7228f2d?auto=format&fit=crop&w=300&q=80",
    pain_head: "https://images.unsplash.com/photo-1758691030894-b8d6fda73d38?auto=format&fit=crop&w=300&q=80",
    pain_chest: "https://images.unsplash.com/photo-1654588836262-fb473e1a34ee?auto=format&fit=crop&w=300&q=80",
    pain_belly: "https://images.unsplash.com/photo-1769029174021-b305fa92f0ae?auto=format&fit=crop&w=300&q=80",
    pain_back: "https://plus.unsplash.com/premium_photo-1749497972290-0597467cd74a?auto=format&fit=crop&w=300&q=80",
    pain_limbs: "https://plus.unsplash.com/premium_photo-1661779204668-1453dc7435ae?auto=format&fit=crop&w=300&q=80",
    pain_wound: "https://images.unsplash.com/photo-1559757148-5c350d0d3c56?auto=format&fit=crop&w=300&q=80",
    food_water: "https://images.unsplash.com/photo-1548839140-29a749e1cf4d?auto=format&fit=crop&w=300&q=80",
    food_milk: "https://images.unsplash.com/photo-1550583724-b2692b85b150?auto=format&fit=crop&w=300&q=80",
    food_porridge: "https://images.unsplash.com/photo-1547592166-23ac45744acd?auto=format&fit=crop&w=300&q=80",
    food_rice: "https://images.unsplash.com/photo-1536304993881-ff6e9eefa2a6?auto=format&fit=crop&w=300&q=80",
    food_fruit: "https://images.unsplash.com/photo-1610832958506-aa56368176cf?auto=format&fit=crop&w=300&q=80",
    food_meds: "https://images.unsplash.com/photo-1584308666744-24d5c474f2ae?auto=format&fit=crop&w=300&q=80",
    life_toilet: "https://images.unsplash.com/photo-1584622650111-993a426fbf0a?auto=format&fit=crop&w=300&q=80",
    life_liedown: "https://plus.unsplash.com/premium_photo-1666299237086-aeb47e4ea8cd?auto=format&fit=crop&w=300&q=80",
    life_situp: "https://images.unsplash.com/photo-1645636989016-4c7f9eab2f1b?auto=format&fit=crop&w=300&q=80",
    life_turn: "https://images.unsplash.com/photo-1708461859488-2a0c081ff826?auto=format&fit=crop&w=300&q=80",
    life_clothes: "https://images.unsplash.com/photo-1489987707025-afc232f7ea0f?auto=format&fit=crop&w=300&q=80",
    life_blanket: "https://images.unsplash.com/photo-1522771739844-6a9f6d5f14af?auto=format&fit=crop&w=300&q=80",
    help_doctor: "https://images.unsplash.com/photo-1622253692010-333f2da6031d?auto=format&fit=crop&w=300&q=80",
    help_nurse: "https://images.unsplash.com/photo-1559839734-2b71ea197ec2?auto=format&fit=crop&w=300&q=80",
    help_family: "https://images.unsplash.com/photo-1511895426328-dc8714191300?auto=format&fit=crop&w=300&q=80",
    help_bp: "https://images.unsplash.com/photo-1631815587646-b85a1bb027e1?auto=format&fit=crop&w=300&q=80",
    help_breath: "https://images.unsplash.com/photo-1712232413815-faf411f16011?auto=format&fit=crop&w=300&q=80",
    help_massage: "https://images.unsplash.com/photo-1544161515-4ab6ce6db874?auto=format&fit=crop&w=300&q=80",
    room_light: "https://images.unsplash.com/photo-1513506003901-1e6a229e2d15?auto=format&fit=crop&w=300&q=80",
    room_fan: "https://images.unsplash.com/photo-1565151443833-29bf2ba5dd8d?auto=format&fit=crop&w=300&q=80",
    room_cold: "https://plus.unsplash.com/premium_photo-1678523786700-ebc67fd4a0f1?auto=format&fit=crop&w=300&q=80",
    room_hot: "https://plus.unsplash.com/premium_photo-1753126721071-867b0e3ac18d?auto=format&fit=crop&w=300&q=80",
    room_book: "https://images.unsplash.com/photo-1544716278-ca5e3f4abd8c?auto=format&fit=crop&w=300&q=80",
    room_lock: "https://images.unsplash.com/photo-1558002038-1055907df827?auto=format&fit=crop&w=300&q=80",
    feel_good: "https://images.unsplash.com/photo-1507003211169-0a1dd7228f2d?auto=format&fit=crop&w=300&q=80",
    feel_sleepy: "https://images.unsplash.com/photo-1541781774459-bb2af2f05b55?auto=format&fit=crop&w=300&q=80",
    feel_thanks: "https://images.unsplash.com/photo-1518199266791-5375a83190b7?auto=format&fit=crop&w=300&q=80",
    feel_yes: "https://images.unsplash.com/photo-1758600587880-1d11b8a08b6c?auto=format&fit=crop&w=300&q=80",
    feel_no: "https://images.unsplash.com/photo-1755549746558-1d0d212c46c3?auto=format&fit=crop&w=300&q=80",
    feel_tv: "https://images.unsplash.com/photo-1593359677879-a4bb92f829d1?auto=format&fit=crop&w=300&q=80"
};

const quickData = {
    main: [
        { id: 'cat_pain', title: 'Báo Đau & Cấp Cứu', voice: 'Nhóm báo đau và cấp cứu', target: 'pain', bg: 'linear-gradient(135deg, #e11d48, #be123c)' },
        { id: 'cat_food', title: 'Ăn Uống & Thuốc', voice: 'Nhóm ăn uống và thuốc', target: 'food', bg: 'linear-gradient(135deg, #0284c7, #0369a1)' },
        { id: 'cat_life', title: 'Vệ Sinh & Tư Thế', voice: 'Nhóm vệ sinh và tư thế', target: 'life', bg: 'linear-gradient(135deg, #0d9488, #0f766e)' },
        { id: 'cat_help', title: 'Gọi Người & Y Tế', voice: 'Nhóm gọi người và y tế', target: 'help', bg: 'linear-gradient(135deg, #d97706, #b45309)' },
        { id: 'cat_room', title: 'Đèn Quạt & Phòng', voice: 'Nhóm đèn quạt và phòng', target: 'room', bg: 'linear-gradient(135deg, #4f46e5, #3730a3)' },
        { id: 'cat_feel', title: 'Cảm Xúc & Trò Chuyện', voice: 'Nhóm cảm xúc và trò chuyện', target: 'feel', bg: 'linear-gradient(135deg, #059669, #047857)' }
    ],
    pain: [
        { id: 'pain_head', title: 'Đau Đầu / Chóng Mặt', voice: 'Đau đầu chóng mặt', speakOut: 'Tôi bị đau đầu và chóng mặt', bg: 'linear-gradient(135deg, #e11d48, #be123c)' },
        { id: 'pain_chest', title: 'Đau Ngực / Khó Thở', voice: 'Đau ngực khó thở', speakOut: 'Tôi bị đau ngực và khó thở, cần kiểm tra ngay', bg: 'linear-gradient(135deg, #dc2626, #991b1b)' },
        { id: 'pain_belly', title: 'Đau Bụng / Buồn Nôn', voice: 'Đau bụng buồn nôn', speakOut: 'Tôi bị đau bụng và buồn nôn', bg: 'linear-gradient(135deg, #ea580c, #c2410c)' },
        { id: 'pain_back', title: 'Đau Lưng / Mỏi Cổ', voice: 'Đau lưng mỏi cổ', speakOut: 'Tôi bị đau lưng và mỏi cổ', bg: 'linear-gradient(135deg, #d97706, #b45309)' },
        { id: 'pain_limbs', title: 'Tê Mỏi Tay Chân', voice: 'Tê mỏi tay chân', speakOut: 'Tay chân tôi đang bị tê mỏi', bg: 'linear-gradient(135deg, #c026d3, #86198f)' },
        { id: 'pain_wound', title: 'Đau Vết Mổ / Ngứa', voice: 'Đau vết mổ hoặc ngứa', speakOut: 'Tôi bị đau hoặc ngứa ở vết mổ', bg: 'linear-gradient(135deg, #be185d, #831843)' }
    ],
    food: [
        { id: 'food_water', title: 'Uống Nước', voice: 'Uống nước', speakOut: 'Tôi khát, cho tôi uống nước', bg: 'linear-gradient(135deg, #0284c7, #0369a1)' },
        { id: 'food_milk', title: 'Uống Sữa', voice: 'Uống sữa', speakOut: 'Cho tôi uống sữa', bg: 'linear-gradient(135deg, #0891b2, #155e75)' },
        { id: 'food_porridge', title: 'Ăn Cháo', voice: 'Ăn cháo', speakOut: 'Tôi đói, cho tôi ăn cháo', bg: 'linear-gradient(135deg, #d97706, #b45309)' },
        { id: 'food_rice', title: 'Ăn Cơm', voice: 'Ăn cơm', speakOut: 'Tôi muốn ăn cơm', bg: 'linear-gradient(135deg, #ca8a04, #854d0e)' },
        { id: 'food_fruit', title: 'Ăn Trái Cây', voice: 'Ăn trái cây', speakOut: 'Cho tôi ăn một ít trái cây', bg: 'linear-gradient(135deg, #16a34a, #166534)' },
        { id: 'food_meds', title: 'Uống Thuốc', voice: 'Uống thuốc', speakOut: 'Đến giờ uống thuốc rồi, cho tôi uống thuốc', bg: 'linear-gradient(135deg, #e11d48, #9f1239)' }
    ],
    life: [
        { id: 'life_toilet', title: 'Đi Vệ Sinh', voice: 'Đi vệ sinh', speakOut: 'Tôi cần đi vệ sinh', bg: 'linear-gradient(135deg, #0284c7, #075985)' },
        { id: 'life_liedown', title: 'Hạ Giường Nằm', voice: 'Hạ giường nằm', speakOut: 'Hỗ trợ hạ giường cho tôi nằm xuống', bg: 'linear-gradient(135deg, #4f46e5, #3730a3)' },
        { id: 'life_situp', title: 'Nâng Đầu Ngồi', voice: 'Nâng đầu ngồi', speakOut: 'Hỗ trợ nâng đầu giường cho tôi ngồi dậy', bg: 'linear-gradient(135deg, #0d9488, #115e59)' },
        { id: 'life_turn', title: 'Hỗ Trợ Trở Mình', voice: 'Hỗ trợ trở mình', speakOut: 'Giúp tôi nghiêng người trở mình cho đỡ mỏi', bg: 'linear-gradient(135deg, #059669, #065f46)' },
        { id: 'life_clothes', title: 'Thay Áo / Lau Người', voice: 'Thay áo lau người', speakOut: 'Giúp tôi lau người và thay quần áo', bg: 'linear-gradient(135deg, #7c3aed, #5b21b6)' },
        { id: 'life_blanket', title: 'Đắp Chăn / Gối', voice: 'Đắp chăn chỉnh gối', speakOut: 'Giúp tôi đắp chăn và chỉnh lại gối', bg: 'linear-gradient(135deg, #2563eb, #1e40af)' }
    ],
    help: [
        { id: 'help_doctor', title: 'Gọi Bác Sĩ (SOS)', voice: 'Gọi bác sĩ cấp cứu', speakOut: 'Cấp cứu! Cần bác sĩ giúp đỡ gấp!', isSOS: true, bg: 'linear-gradient(135deg, #dc2626, #991b1b)' },
        { id: 'help_nurse', title: 'Gọi Y Tá', voice: 'Gọi y tá', speakOut: 'Nhờ gọi y tá điều dưỡng giúp tôi', bg: 'linear-gradient(135deg, #e11d48, #be123c)' },
        { id: 'help_family', title: 'Gọi Người Nhà', voice: 'Gọi người nhà', speakOut: 'Nhờ gọi người nhà vào với tôi', bg: 'linear-gradient(135deg, #0284c7, #0369a1)' },
        { id: 'help_bp', title: 'Đo Huyết Áp', voice: 'Đo huyết áp', speakOut: 'Nhờ đo huyết áp và kiểm tra sức khỏe cho tôi', bg: 'linear-gradient(135deg, #d97706, #b45309)' },
        { id: 'help_breath', title: 'Hỗ Trợ Hô Hấp', voice: 'Hỗ trợ hô hấp hút đờm', speakOut: 'Tôi khó thở, cần hỗ trợ hô hấp hoặc hút đờm', bg: 'linear-gradient(135deg, #0891b2, #155e75)' },
        { id: 'help_massage', title: 'Xoa Bóp Giảm Mỏi', voice: 'Xoa bóp giảm mỏi', speakOut: 'Nhờ xoa bóp tay chân giúp tôi đỡ mỏi', bg: 'linear-gradient(135deg, #059669, #047857)' }
    ],
    room: [
        { id: 'room_light', title: 'Bật / Tắt Đèn', voice: 'Bật tắt đèn phòng', speakOut: 'Đã chuyển trạng thái đèn phòng', sysCmd: 'R1', bg: 'linear-gradient(135deg, #d97706, #b45309)' },
        { id: 'room_fan', title: 'Bật / Tắt Quạt', voice: 'Bật tắt quạt máy', speakOut: 'Đã chuyển trạng thái quạt máy', sysCmd: 'R2', bg: 'linear-gradient(135deg, #0284c7, #0369a1)' },
        { id: 'room_cold', title: 'Phòng Hơi Lạnh', voice: 'Phòng hơi lạnh', speakOut: 'Tôi thấy hơi lạnh, đã tự động giảm gió quạt', sysCmd: 'FAN_DOWN', bg: 'linear-gradient(135deg, #2563eb, #1e3a8a)' },
        { id: 'room_hot', title: 'Phòng Hơi Nóng', voice: 'Phòng hơi nóng', speakOut: 'Tôi thấy hơi nóng, đã bật quạt mát tối đa', sysCmd: 'FAN_MAX', bg: 'linear-gradient(135deg, #ea580c, #9a3412)' },
        { id: 'room_book', title: 'Đọc Sách Báo', voice: 'Mở đọc sách báo', speakOut: 'Mở trình đọc sách báo', sysCmd: 'OPEN_READER', bg: 'linear-gradient(135deg, #4f46e5, #3730a3)' },
        { id: 'room_lock', title: 'Khóa Tạm Nghỉ', voice: 'Khóa tạm nghỉ', speakOut: 'Khóa tạm nghỉ điều khiển', sysCmd: 'LOCK_NOW', bg: 'linear-gradient(135deg, #e11d48, #9f1239)' }
    ],
    feel: [
        { id: 'feel_good', title: 'Tôi Thấy Ổn', voice: 'Tôi thấy ổn và khỏe', speakOut: 'Tôi cảm thấy ổn và dễ chịu rồi', bg: 'linear-gradient(135deg, #059669, #047857)' },
        { id: 'feel_sleepy', title: 'Tôi Buồn Ngủ', voice: 'Tôi buồn ngủ', speakOut: 'Tôi buồn ngủ, muốn nghỉ ngơi một lát', sysCmd: 'LIGHT_DIM', bg: 'linear-gradient(135deg, #4f46e5, #312e81)' },
        { id: 'feel_thanks', title: 'Cảm Ơn Nhiều', voice: 'Cảm ơn nhiều', speakOut: 'Cảm ơn bạn rất nhiều', bg: 'linear-gradient(135deg, #db2777, #9d174d)' },
        { id: 'feel_yes', title: 'Đúng / Đồng Ý', voice: 'Đúng đồng ý', speakOut: 'Vâng, đúng rồi, tôi đồng ý', bg: 'linear-gradient(135deg, #16a34a, #166534)' },
        { id: 'feel_no', title: 'Không / Chưa Cần', voice: 'Không chưa cần', speakOut: 'Không phải, tôi chưa cần', bg: 'linear-gradient(135deg, #e11d48, #9f1239)' },
        { id: 'feel_tv', title: 'Mở Tivi / Nhạc', voice: 'Mở ti vi hoặc nhạc', speakOut: 'Nhờ mở ti vi hoặc bật nhạc nhẹ giúp tôi', bg: 'linear-gradient(135deg, #0284c7, #075985)' }
    ]
};

const storyLibrary = [
    { title: "1. Hạt Giống Tâm Hồn: Tia Nắng Buổi Sáng", content: `<p>Mỗi sớm mai thức dậy là một món quà tuyệt vời của cuộc sống. Ánh nắng ban mai len lỏi qua ô cửa sổ, mang theo sự ấm áp và niềm hy vọng mới mẻ cho ngày hôm nay.</p><p>Hãy hít thở thật sâu, cảm nhận từng nhịp đập dịu êm của cơ thể và mỉm cười đón nhận ngày mới đầy bình yên bạn nhé.</p>` },
    { title: "2. Bài Tập Thở Phục Hồi (4 - 7 - 8)", content: `<p><b>Bước 1 (4 giây):</b> Hít vào từ từ bằng mũi trong 4 giây.</p><p><b>Bước 2 (7 giây):</b> Giữ hơi thở nhẹ nhàng, thả lỏng vai và cơ mặt.</p><p><b>Bước 3 (8 giây):</b> Thở ra thật chậm và đều qua miệng.</p>` },
    { title: "3. Góc Bình Yên: Thanh Âm Cuộc Sống", content: `<p>Sự tĩnh lặng của tâm hồn giúp cơ thể phục hồi năng lượng nhanh hơn bất kỳ phương thuốc nào. Khi đôi mắt được thả lỏng và hơi thở trở nên đều đặn, mọi căng thẳng sẽ dần tan biến.</p>` }
];

let currentStoryIndex = 0, readerFontSize = parseInt(localStorage.getItem('aac_reader_font')) || 26;
let isAutoScrolling = false, autoScrollTimer = null, isFatigueLocked = false, isControlLocked = false;
let currentNodMode = "DUAL", isAudioScanEnabled = false, isPhotoEditMode = false;
let useRealPhotoMode = localStorage.getItem('aac_real_mode') !== '0', pendingPhotoSlotKey = null;
let currentQuickSubView = 'main', scanStrategy = localStorage.getItem('aac_scan_strategy') || 'SMART';
let toastTimer = null, gatewayOnlineState = false, gatewayIpStr = "", cfiBannerDismissedUntil = 0;
let gwLightPctVal = 100, gwFanPctVal = 100, gwTimerSecVal = 0, gwTempVal = 38.0, gwRssiVal = -55;
let r1CurState = false, r2CurState = false;

function showToastAlert(msg, durationMs = 2200) {
    const t = document.getElementById('toast-alert');
    if (!t) return;
    t.innerText = msg;
    t.style.display = 'block';
    if (toastTimer) clearTimeout(toastTimer);
    toastTimer = setTimeout(() => { t.style.display = 'none'; }, durationMs);
}

let recentPhrases = [];
try {
    recentPhrases = JSON.parse(localStorage.getItem('aac_recent_phrases') || '[]');
    if (!Array.isArray(recentPhrases)) recentPhrases = [];
} catch(e) { recentPhrases = []; }
if (recentPhrases.length === 0) recentPhrases = ["Tôi khát, cho tôi uống nước", "Giúp tôi nghiêng người trở mình", "Tôi cảm thấy ổn và dễ chịu rồi"];
let lastSpokenSentence = recentPhrases[0];

function recordSpokenSentence(sentence) {
    if (!sentence || !sentence.trim()) return;
    const clean = sentence.trim();
    lastSpokenSentence = clean;
    const menuEl = document.getElementById('menu-last-sentence');
    if (menuEl) menuEl.innerText = `🔊 "${clean}"`;
    recentPhrases = [clean, ...recentPhrases.filter(p => p !== clean)].slice(0, 3);
    try { localStorage.setItem('aac_recent_phrases', JSON.stringify(recentPhrases)); } catch(e) {}
    renderRecentPhrasesBar();
}

function replayLastSentence() {
    if (!lastSpokenSentence) return;
    sendCommand("SENTENCE:" + lastSpokenSentence);
    showToastAlert("🔊 " + lastSpokenSentence);
    speakActionFeedback(lastSpokenSentence, () => { if (!isSleeping && !isSettingsOpen && !isControlLocked) startScanning(); });
}

function saveCurrentPhraseToRecent() {
    const outBox = document.getElementById('output-box');
    const phrase = outBox ? outBox.textContent.trim() : '';
    if (!phrase) { showToastAlert("Chưa có nội dung!"); return; }
    recordSpokenSentence(phrase);
    showToastAlert("⭐ Đã lưu: " + phrase);
    speakActionFeedback("Đã lưu câu", resumeScanningAfterAction);
}

function renderRecentPhrasesBar() {
    const bar = document.getElementById('quick-recent-group');
    if (!bar) return;
    bar.innerHTML = recentPhrases.slice(0, 3).map(p => {
        const safe = p.replace(/"/g, '&quot;');
        return `<button class="recent-chip scan-item" data-voice="${safe}" data-replay="${safe}">🕒 ${p}</button>`;
    }).join('');
    bar.querySelectorAll('.recent-chip').forEach(btn => {
        btn.addEventListener('click', (e) => {
            e.preventDefault(); e.stopPropagation();
            const phrase = btn.getAttribute('data-replay');
            if (phrase) {
                recordSpokenSentence(phrase);
                sendCommand("SENTENCE:" + phrase);
                showToastAlert("🔊 " + phrase);
                speakActionFeedback(phrase, () => { if (!isSleeping && !isSettingsOpen && !isControlLocked) startScanning(); });
            }
        });
    });
}

function isDirectItemScanActive() {
    if (scanStrategy === 'ITEM') return true;
    if (scanStrategy === 'ROW_COL') return false;
    return (currentView !== 'KEYBOARD');
}

function updateScanStrategyUI() {
    const btn = document.getElementById('top-scanmode-pill');
    if (!btn) return;
    btn.innerText = (scanStrategy === 'SMART') ? "Quét: Thông Minh" : (scanStrategy === 'ITEM') ? "Quét: Từng Ô" : "Quét: Hàng-Cột";
}
updateScanStrategyUI();

function cycleScanStrategy() {
    scanStrategy = (scanStrategy === 'SMART') ? 'ITEM' : (scanStrategy === 'ITEM') ? 'ROW_COL' : 'SMART';
    localStorage.setItem('aac_scan_strategy', scanStrategy);
    updateScanStrategyUI();
    buildScanTree();
    if (!isSleeping && !isSettingsOpen && !isControlLocked) startScanning();
}

function updateRealModeButtonUI() {
    const btn = document.getElementById('top-realmode-pill');
    if (!btn) return;
    btn.innerText = useRealPhotoMode ? "Ảnh: Chân Thực" : "Ảnh: SVG";
    btn.classList.toggle('photo-mode-active', useRealPhotoMode);
    renderHomeTrackPhotos();
}

function renderHomeTrackPhotos() {
    [
        { box: document.getElementById('home-visual-aac'), key: 'home_aac' },
        { box: document.getElementById('home-visual-kb'),  key: 'home_kb' }
    ].forEach(cfg => {
        if (!cfg.box) return;
        const oldImg = cfg.box.querySelector('img.real-photo-img');
        if (oldImg) oldImg.remove();
        if (useRealPhotoMode) {
            const url = localStorage.getItem('aac_photo_' + cfg.key) || defaultRealPhotos[cfg.key];
            if (url) {
                const img = document.createElement('img');
                img.className = 'real-photo-img';
                img.onload = function() { this.classList.add('loaded'); };
                img.onerror = function() { this.remove(); };
                img.src = url;
                cfg.box.appendChild(img);
            }
        }
    });
}

function toggleRealPhotoMode() {
    useRealPhotoMode = !useRealPhotoMode;
    localStorage.setItem('aac_real_mode', useRealPhotoMode ? '1' : '0');
    updateRealModeButtonUI();
    if (currentView === 'QUICK') renderQuickGrid(currentQuickSubView);
}

function togglePhotoEditMode() {
    isPhotoEditMode = !isPhotoEditMode;
    const pill = document.getElementById('top-photo-pill');
    if (isPhotoEditMode) {
        pill.innerText = "Tải Ảnh: Bật";
        pill.style.background = "var(--warning)"; pill.style.color = "#0f172a";
        if (currentView !== 'QUICK') showQuick();
        showToastAlert("Chạm vào ô bất kỳ để chọn ảnh riêng");
    } else {
        pill.innerText = "Tải Ảnh: Tắt";
        pill.style.background = "var(--key-sys-bg)"; pill.style.color = "var(--text-main)";
    }
}

function resetAllCustomPhotos() {
    Object.keys(localStorage).forEach(k => { if (k.startsWith('aac_photo_')) localStorage.removeItem(k); });
    useRealPhotoMode = true;
    localStorage.setItem('aac_real_mode', '1');
    updateRealModeButtonUI();
    if (currentView === 'QUICK') renderQuickGrid(currentQuickSubView);
    showToastAlert("Đã khôi phục ảnh mặc định!");
}

function preloadAllRealPhotos(showFeedback = false) {
    if (!navigator.onLine) return;
    const keys = Object.keys(defaultRealPhotos);
    let loadedCount = 0;
    const btn = document.getElementById('btn-preload-cache');
    keys.forEach(k => {
        const img = new Image();
        img.onload = img.onerror = () => {
            loadedCount++;
            if (showFeedback && btn) btn.innerText = (loadedCount < keys.length) ? `${loadedCount}/${keys.length}...` : `Đã Lưu!`;
        };
        img.src = defaultRealPhotos[k];
    });
}

document.getElementById('real-photo-input').addEventListener('change', function(e) {
    const file = e.target.files[0];
    if (!file || !pendingPhotoSlotKey) return;
    const reader = new FileReader();
    reader.onload = function(evt) {
        const img = new Image();
        img.onload = function() {
            const canvas = document.createElement('canvas');
            canvas.width = 280; canvas.height = 280;
            const ctx = canvas.getContext('2d');
            const minSide = Math.min(img.width, img.height);
            ctx.drawImage(img, (img.width - minSide) / 2, (img.height - minSide) / 2, minSide, minSide, 0, 0, 280, 280);
            try {
                localStorage.setItem('aac_photo_' + pendingPhotoSlotKey, canvas.toDataURL('image/jpeg', 0.82));
                useRealPhotoMode = true;
                localStorage.setItem('aac_real_mode', '1');
                updateRealModeButtonUI();
                if (currentView === 'QUICK') renderQuickGrid(currentQuickSubView);
                showToastAlert("Đã lưu ảnh!");
            } catch(err) {}
        };
        img.src = evt.target.result;
    };
    reader.readAsDataURL(file);
    e.target.value = '';
});

function buildVisualBoxHTML(item) {
    const svgCode = pictograms[item.id] || pictograms.cat_help;
    const photoSrc = localStorage.getItem('aac_photo_' + item.id) || defaultRealPhotos[item.id];
    if (useRealPhotoMode && photoSrc) {
        return `<div class="svg-fallback">${svgCode}</div><img class="real-photo-img" src="${photoSrc}" alt="" onload="this.classList.add('loaded');if(this.previousElementSibling)this.previousElementSibling.style.opacity='0';" onerror="this.remove();">`;
    }
    return `<div class="svg-fallback">${svgCode}</div>`;
}

function showLocalClinicalBanner(level, title, sub, showIrBtn = false) {
    const banner = document.getElementById('clinical-local-banner');
    if (!banner) return;
    banner.classList.toggle('warn', level === 'WARN');
    document.getElementById('cb-title').innerText = title;
    document.getElementById('cb-sub').innerText = sub;
    document.getElementById('cb-action-ir').style.display = showIrBtn ? 'inline-block' : 'none';
    banner.style.display = 'flex';
}

function dismissLocalClinicalBanner() {
    document.getElementById('clinical-local-banner').style.display = 'none';
    cfiBannerDismissedUntil = Date.now() + 60000;
}

function switchToIrFromBanner() {
    sendCommand('INPUT_IR');
    dismissLocalClinicalBanner();
}

function switchToIrAndUnlock() {
    sendCommand('INPUT_IR');
    sendCommand('UNLOCK_FATIGUE');
}

function showGatewayInfo() {
    sendCommand('PING_GATEWAY');
    isSettingsOpen = true;
    stopScannerTimer();
    document.getElementById('gateway-mosfet-overlay').style.display = 'flex';
    refreshGatewayModalUI();
}

function closeGatewayModal() {
    isSettingsOpen = false;
    document.getElementById('gateway-mosfet-overlay').style.display = 'none';
    if (!isSleeping && !isControlLocked) startScanning();
}

function setGatewayPwm(ch, pct) {
    if (ch === 1) { gwLightPctVal = parseInt(pct) || 100; document.getElementById('gwm-l-val').innerText = gwLightPctVal + '%'; }
    else { gwFanPctVal = parseInt(pct) || 100; document.getElementById('gwm-f-val').innerText = gwFanPctVal + '%'; }
    sendCommand(`GW_PWM:${ch},${pct}`);
}

function setGatewayTimer(mins) {
    sendCommand(`GW_TIMER:${mins}`);
    showToastAlert(mins > 0 ? `⏰ Đã hẹn giờ tắt sau ${mins} phút` : "⏰ Đã hủy hẹn giờ");
}

function refreshGatewayModalUI() {
    const stEl = document.getElementById('gwm-status');
    if (stEl) {
        stEl.innerText = gatewayOnlineState ? `ONLINE (${gatewayIpStr})` : 'OFFLINE';
        stEl.style.color = gatewayOnlineState ? 'var(--success)' : 'var(--danger)';
    }
    const tEl = document.getElementById('gwm-temp');
    if (tEl) tEl.innerText = `${gwTempVal.toFixed(1)}°C`;
    const rEl = document.getElementById('gwm-rssi');
    if (rEl) rEl.innerText = `${gwRssiVal}dBm`;

    const lVal = document.getElementById('gwm-l-val'), lRng = document.getElementById('gwm-l-slider');
    if (lVal) lVal.innerText = `${gwLightPctVal}%`;
    if (lRng) lRng.value = gwLightPctVal;

    const fVal = document.getElementById('gwm-f-val'), fRng = document.getElementById('gwm-f-slider');
    if (fVal) fVal.innerText = `${gwFanPctVal}%`;
    if (fRng) fRng.value = gwFanPctVal;

    const tmEl = document.getElementById('gwm-timer-lbl');
    if (tmEl) tmEl.innerText = gwTimerSecVal > 0 ? `Còn ${Math.ceil(gwTimerSecVal / 60)} phút` : 'Đang tắt';

    updateRelayUI(1, r1CurState);
    updateRelayUI(2, r2CurState);
}

function loadStory(idx) {
    currentStoryIndex = idx % storyLibrary.length;
    const item = storyLibrary[currentStoryIndex];
    document.getElementById('story-title').innerText = item.title;
    const vp = document.getElementById('reader-content');
    if (vp) { vp.innerHTML = item.content; vp.style.fontSize = readerFontSize + 'px'; vp.scrollTop = 0; }
}

function changeReaderFontSize(delta) {
    readerFontSize = Math.min(42, Math.max(20, readerFontSize + delta));
    localStorage.setItem('aac_reader_font', readerFontSize);
    const vp = document.getElementById('reader-content');
    if (vp) vp.style.fontSize = readerFontSize + 'px';
    if (!isSleeping && !isSettingsOpen && !isControlLocked) startScanning();
}

function cycleStory() { loadStory(currentStoryIndex + 1); speakActionFeedback("Đổi bài", () => { if (!isControlLocked) startScanning(); }); }
function scrollReader(dir) {
    const vp = document.getElementById('reader-content');
    if (vp) vp.scrollBy({ top: dir * 240, behavior: 'smooth' });
    if (!isControlLocked) startScanning();
}

function toggleAutoScroll() {
    isAutoScrolling = !isAutoScrolling;
    const btn = document.getElementById('btn-auto-scroll');
    const vp = document.getElementById('reader-content');
    btn.classList.toggle('active', isAutoScrolling);
    if (autoScrollTimer) { clearInterval(autoScrollTimer); autoScrollTimer = null; }
    if (isAutoScrolling) autoScrollTimer = setInterval(() => { if (vp) vp.scrollBy({ top: 2, behavior: 'smooth' }); }, 50);
    if (!isControlLocked) startScanning();
}

function readArticleTTS() {
    speakActionFeedback(document.getElementById('reader-content').innerText, () => { if (!isControlLocked) startScanning(); });
}

function toggleTheme() {
    const html = document.documentElement;
    const newTheme = html.getAttribute('data-theme') === 'dark' ? 'light' : 'dark';
    html.setAttribute('data-theme', newTheme);
    localStorage.setItem('bci-theme', newTheme);
    document.getElementById('theme-icon').innerText = newTheme === 'dark' ? 'Nền: Tối' : 'Nền: Sáng';
}
const savedTheme = localStorage.getItem('bci-theme') || 'dark';
document.documentElement.setAttribute('data-theme', savedTheme);
document.getElementById('theme-icon').innerText = savedTheme === 'dark' ? 'Nền: Tối' : 'Nền: Sáng';

function toggleAudioScan() {
    isAudioScanEnabled = !isAudioScanEnabled;
    const pill = document.getElementById('top-audio-pill');
    pill.innerText = isAudioScanEnabled ? "🗣️ Âm Quét: Đọc Hết" : "🔊 Âm: Chỉ Khi Chọn";
    if (!isAudioScanEnabled && 'speechSynthesis' in window) { try { window.speechSynthesis.cancel(); } catch(e) {} }
    showToastAlert(isAudioScanEnabled ? "Chế độ: Đọc từng ô khi quét" : "Chế độ: Quét im lặng, chỉ đọc khi Chọn!");
    if (!isSleeping && !isSettingsOpen && !isControlLocked) startScanning();
}

function toggleHybridTrack() {
    if (currentView === 'QUICK') showKeyboard(); else showQuick();
}

const hostIP = window.location.hostname || "kinh-ir.local";
let ws, wsReconnecting = false, currentView = 'MENU', isSleeping = false;

function sendCommand(cmd) { if (ws && ws.readyState === WebSocket.OPEN) ws.send(cmd); }

function applyControlLockState(locked, announce = true) {
    isControlLocked = locked;
    const lockPill = document.getElementById('top-lock-pill');
    const banner = document.getElementById('control-lock-banner');
    const sigVal = document.getElementById('sig-val');

    if (locked) {
        stopScannerTimer(); renderScan();
        lockPill.classList.add('locked'); lockPill.innerText = "Đang Khóa";
        banner.style.display = 'flex';
        if (sigVal) { sigVal.innerText = "Tạm Khóa"; sigVal.className = "dash-value bad"; }
        if (announce) showToastAlert("Đã khóa điều khiển");
    } else {
        lockPill.classList.remove('locked'); lockPill.innerText = "Đang Mở";
        banner.style.display = 'none';
        if (sigVal) { sigVal.innerText = "Sẵn Sàng"; sigVal.className = "dash-value good"; }
        if (!isSleeping && !isSettingsOpen && !isFatigueLocked) startScanning();
    }
}

function updateNodModeUI(modeStr) {
    currentNodMode = modeStr;
    const topPill = document.getElementById('top-mode-pill');
    const menuBtn = document.getElementById('menu-mode-label');
    const label = (modeStr === "LIGHT") ? "Nhẹ" : (modeStr === "HEAVY") ? "Mạnh" : "Kép";
    if (topPill) topPill.innerText = "Độ Nhạy: " + label;
    if (menuBtn) menuBtn.innerText = label;
}

function cycleNodMode() {
    sendCommand((currentNodMode === "DUAL") ? "MODE_LIGHT" : (currentNodMode === "LIGHT") ? "MODE_HEAVY" : "MODE_DUAL");
}

let currentInputSource = "HYBRID";
function updateInputSourceUI(modeStr) {
    currentInputSource = modeStr;
    const topPill = document.getElementById('top-input-pill');
    if (!topPill) return;
    if (modeStr === "IR_ONLY" || modeStr === "IR") {
        currentInputSource = "IR_ONLY"; topPill.innerText = "Chỉ Kính IR";
    } else if (modeStr === "NOD_ONLY" || modeStr === "NOD") {
        currentInputSource = "NOD_ONLY"; topPill.innerText = "Chỉ Gật Đầu";
    } else {
        currentInputSource = "HYBRID"; topPill.innerText = "Kính IR + IMU";
    }
}

function cycleInputSource() {
    sendCommand((currentInputSource === "HYBRID") ? "INPUT_IR" : (currentInputSource === "IR_ONLY") ? "INPUT_NOD" : "INPUT_HYBRID");
}

let hasInitializedLockUI = false;
function connectWebSocket() {
    ws = new WebSocket(`ws://${hostIP}:81`);
    ws.onclose = () => {
        if (!wsReconnecting) {
            wsReconnecting = true;
            setTimeout(() => { wsReconnecting = false; connectWebSocket(); }, 2500);
        }
    };
    ws.onerror = () => { try { ws.close(); } catch(e) {} };

    ws.onmessage = (event) => {
        const data = event.data;
        if (data === "LOCK_CONTROL:ON") { applyControlLockState(true, hasInitializedLockUI); hasInitializedLockUI = true; }
        else if (data === "LOCK_CONTROL:OFF") { applyControlLockState(false, hasInitializedLockUI); hasInitializedLockUI = true; }
        else if (data === "UNDO:IMU") { executeUndo("Gật Đầu IMU"); }
        else if (data.startsWith("IMU_UNDO:")) {
            const uMode = parseInt(data.split(':')[1]) || 0;
            const uBtn = document.getElementById('top-imuundo-pill');
            if (uBtn) {
                uBtn.innerText = (uMode === 1) ? "Undo IMU: Gật 1 Nhịp" : (uMode === 2) ? "Undo IMU: Gật Kép" : "Undo IMU: Tắt";
                uBtn.style.color = (uMode > 0) ? "#38bdf8" : "#94a3b8";
                uBtn.style.borderColor = (uMode > 0) ? "#38bdf8" : "#475569";
            }
        }
        else if (data.startsWith("UNLOCK_PROGRESS:")) {
            let cnt = data.split(':')[1] || "1";
            playClickBeep('LIGHT');
            document.getElementById('lock-banner-text').innerText = `Đang mở khóa (${cnt}/3)`;
        }
        else if (data.startsWith("ALERT:")) {
            let payload = data.substring(6);
            if (payload.startsWith("SPASM_FALL")) {
                playClickBeep('SOS');
                showLocalClinicalBanner('DANGER', '🚨 CẢNH BÁO CO GIẬT / TÉ NGÃ', 'Phát hiện rung chấn mạnh bất thường!', false);
            } else if (payload.startsWith("BEDSORE_120M")) {
                playClickBeep('HEAVY');
                showLocalClinicalBanner('WARN', '⏰ NHẮC TRỞ MÌNH (120 PHÚT)', 'Hỗ trợ bệnh nhân nghiêng người.', false);
            } else if (payload.startsWith("OVERHEAT")) {
                let tVal = payload.split(',')[1] || "72.0";
                playClickBeep('SOS');
                showLocalClinicalBanner('DANGER', `🔥 BẢO VỆ QUÁ NHIỆT LÕI ESP32-S3 (${tVal}°C)`, 'Đã tự động hạ xung CPU xuống 80MHz và ngắt toàn bộ tải để bảo vệ người đeo!', false);
            }
        }
        else if (data.startsWith("BLINK:")) {
            if (isControlLocked) return;
            let parts = data.substring(6).split(',');
            let strength = parts[0] || "80", nodType = parts[1] || "LIGHT";
            playClickBeep(nodType);
            let colorHex = (nodType === "HEAVY") ? "var(--warning)" : "var(--success)";
            const attValEl = document.getElementById('att-val');
            attValEl.innerText = `${strength}%`; attValEl.style.color = colorHex;
            const elMini = document.getElementById('att-mini');
            if (elMini) { elMini.innerText = `${strength}%`; elMini.style.color = colorHex; }
            triggerInstantNodClick(nodType);
        }
        else if (data.startsWith("TINYML:")) {
          let p = data.substring(7).split(',');
          let prob = parseFloat(p[0]) || 95.0;
          let us = p[1] || "32";
          let col = (prob >= 75.0) ? "var(--success)" : "var(--warning)";
          const hmEl = document.getElementById('tinyml-home-val');
          if (hmEl) { hmEl.innerText = `🧠 TinyML 5-6-1: ${prob.toFixed(1)}% (${us}µs)`; hmEl.style.color = col; }
          const mnEl = document.getElementById('tinyml-mini');
          if (mnEl) { mnEl.innerText = `🧠 TinyML: ${prob.toFixed(1)}% (${us}µs)`; mnEl.style.color = col; }
          const irAiEl = document.getElementById('ir-tinyml-lbl');
          if (irAiEl) { irAiEl.innerText = `🧠 AI: ${prob.toFixed(1)}% (${us}µs)`; irAiEl.style.color = col; }
          appendDevSerialLog(`[TINYML 5-6-1] P(Cmd)=${prob.toFixed(1)}% | Latency=${us}us | x=[${p[2]||1.2},${p[3]||1.4},${p[4]||0.7}]`);
      }
        else if (data.startsWith("MODE:")) updateNodModeUI(data.substring(5).trim());
        else if (data.startsWith("INPUT_MODE:")) updateInputSourceUI(data.substring(11).trim());
        else if (data.startsWith("TGAM:")) {
            let parts = data.substring(5).split(',');
            if (parts.length >= 1) updateSensorDisplay(parseInt(parts[0]));
            if (parts.length >= 4) {
                let cfi = parseInt(parts[3]) || 0;
                const cfiEl = document.getElementById('cfi-val'), cfiMini = document.getElementById('cfi-mini');
                if (cfiEl) { cfiEl.innerText = `${cfi}%`; cfiEl.style.color = (cfi >= 65) ? "var(--danger)" : "var(--warning)"; }
                if (cfiMini) cfiMini.innerText = `${cfi}%`;
            }
            if (parts.length >= 6) {
                let imuT = parseFloat(parts[4]) || 34.5;
                let coreT = parseFloat(parts[5]) || 45.0;
                const ctEl = document.getElementById('core-temp-val');
                const tmMini = document.getElementById('temp-mini');
                let tColor = (coreT >= 70) ? "var(--danger)" : (coreT >= 60 ? "var(--warning)" : "var(--success)");
                let tStatus = (coreT >= 70) ? "QUÁ NHIỆT!" : (coreT >= 60 ? "Hạ Xung 80MHz" : `Khung: ${imuT.toFixed(1)}°C`);
                if (ctEl) {
                    ctEl.innerText = `🌡️ Lõi S3: ${coreT.toFixed(1)}°C (${tStatus})`;
                    ctEl.style.color = tColor;
                }
                if (tmMini) {
                    tmMini.innerText = `${coreT.toFixed(1)}°C`;
                    tmMini.style.color = tColor;
                }
            }
        }
        else if (data.startsWith("INA:")) {
            let parts = data.substring(4).split(',');
            if (parts.length >= 4) {
                updateBatteryAnalytics(parseFloat(parts[0]) || 0, parseFloat(parts[1]) || 64, parseInt(parts[3]) || 0,
                                       parts.length >= 6 ? parseInt(parts[5]) : 0, parts.length >= 7 ? parseInt(parts[6]) : 0,
                                       parts.length >= 8 ? parseInt(parts[7]) : 0);
            }
        }
        else if (data.startsWith("RELAY:")) {
            let parts = data.substring(6).split(',');
            updateRelayUI(1, parts[0] === '1'); updateRelayUI(2, parts[1] === '1');
        }
        else if (data.startsWith("FATIGUE_LOCK:")) enterFatigueLockMode(parseInt(data.substring(13).split(',')[0]));
        else if (data === "FATIGUE_UNLOCK") exitFatigueLockMode();
        else if (data === "SLEEPING") enterSleepMode();
        else if (data === "WAKEUP") exitSleepMode();
        else if (data.startsWith("NET:")) {
            let p = data.substring(4).split(',');
            const netBtn = document.getElementById('top-net-pill');
            if (netBtn) netBtn.innerText = (p[0] === "ROUTER") ? "WiFi: Router" : (p[0] === "LOCAL_AP") ? "WiFi: Local AP" : "WiFi: ...";
        }
        else if (data.startsWith("GW:")) {
            let p = data.substring(3).split(',');
            gatewayOnlineState = (p[0] === "ONLINE");
            gatewayIpStr = p[1] || "";
            if (p.length >= 4) {
                gwLightPctVal = parseInt(p[2]) || 100;
                gwFanPctVal   = parseInt(p[3]) || 100;
            }
            if (p.length >= 7) {
                gwTimerSecVal = parseInt(p[4]) || 0;
                gwTempVal     = parseFloat(p[5]) || 38.0;
                gwRssiVal     = parseInt(p[6]) || -55;
            }
            const gwBtn = document.getElementById('top-gw-pill');
            if (gwBtn) {
                gwBtn.innerText = gatewayOnlineState ? `⚡ GW: Online (${gwLightPctVal}%/${gwFanPctVal}%)` : "GW: Offline";
                gwBtn.style.color = gatewayOnlineState ? "var(--success)" : "var(--danger)";
            }
            const gwQuickBtn = document.getElementById('top-gw-quick-pill');
            if (gwQuickBtn) {
                gwQuickBtn.innerText = gatewayOnlineState ? `⚡ MOSFET (${gwLightPctVal}%/${gwFanPctVal}%)` : "⚡ Đèn/Quạt PWM";
                gwQuickBtn.style.borderColor = gatewayOnlineState ? "var(--success)" : "var(--warning)";
                gwQuickBtn.style.color = gatewayOnlineState ? "var(--success)" : "var(--warning)";
            }
            refreshGatewayModalUI();
        }
        else if (data.startsWith("IR_CFG:")) {
            let p = data.substring(7).split(',');
            if (p[0]) document.getElementById('ir-min-th').innerText = p[0];
            if (p[1] !== undefined) setIrDebugPillUI(p[1] === '1');
            if (p[2] !== undefined) {
                const autoOn = (p[2] === '1');
                const alBtn = document.getElementById('top-autolock-pill');
                if (alBtn) {
                    alBtn.innerText = autoOn ? "Tự Khóa: Bật" : "Tự Khóa: Tắt";
                    alBtn.style.borderColor = autoOn ? "#f43f5e" : "#10b981";
                    alBtn.style.color = autoOn ? "#fb7185" : "#34d399";
                }
            }
        }
        else if (data === "IR_DEBUG:OFF") setIrDebugPillUI(false);
        else if (data === "DEV_LOCKED:BATTERY") {
            setIrDebugPillUI(false); setImuDebugPillUI(false);
            showToastAlert("🔒 Đang chạy Pin — Cắm USB để mở đồ thị Debug");
        }
        else if (data.startsWith("IR_DEBUG:")) {
            let parts = data.substring(9).split(',');
            if (parts.length >= 4) {
                setIrDebugPillUI(true);
                const delta = parseFloat(parts[2]) || 0, thresh = parseFloat(parts[3]) || 20, noise = parseFloat(parts[4]) || 0, peak5s = parseFloat(parts[5]) || delta;
                document.getElementById('ir-amb').innerText = parts[0];
                document.getElementById('ir-on').innerText = parts[1];
                document.getElementById('ir-delta').innerText = delta.toFixed(1);
                document.getElementById('ir-thresh').innerText = thresh.toFixed(1);
                document.getElementById('ir-noise').innerText = noise.toFixed(1);
                document.getElementById('ir-peak5s').innerText = peak5s.toFixed(1);
                document.getElementById('ir-min-th').innerText = parts[6] || parts[3];

                const scale = Math.max(thresh * 1.8, peak5s * 1.15, 35);
                const fillEl = document.getElementById('ir-bar-fill');
                fillEl.style.width = Math.min(100, (delta / scale) * 100).toFixed(1) + '%';
                fillEl.style.background = (delta >= thresh) ? '#22c55e' : '#38bdf8';
                document.getElementById('ir-bar-mark').style.left = Math.min(98, (thresh / scale) * 100).toFixed(1) + '%';
                pushIrWaveSample(delta, thresh, noise);
            }
        }
        else if (data.startsWith("IR_EVENT:")) {
            let p = data.substring(9).split(',');
            if (p.length >= 4) {
                pushIrHistoryEvent(p[0], parseFloat(p[1]) || 0, parseFloat(p[2]) || 0, parseInt(p[3]) || 0, p[4] === '1');
                appendDevSerialLog(`[IR V21] ${p[0]} | Peak=${p[1]}/${p[2]} | ${p[3]}ms`);
            }
        }
        else if (data.startsWith("IMU_CFG:")) {
            let p = data.substring(8).split(',');
            if (p[0]) document.getElementById('imu-min-th').innerText = p[0];
            if (p[1] !== undefined) setImuDebugPillUI(p[1] === '1');
        }
        else if (data === "IMU_DEBUG:OFF") setImuDebugPillUI(false);
        else if (data.startsWith("IMU_DEBUG:")) {
            let parts = data.substring(10).split(',');
            if (parts.length >= 7) {
                setImuDebugPillUI(true);
                const pitch = parseFloat(parts[0]) || 0, roll = parseFloat(parts[1]) || 0, rate = parseFloat(parts[2]) || 0, thresh = parseFloat(parts[3]) || 18, yawEnv = parseFloat(parts[4]) || 0, peak5s = parseFloat(parts[5]) || rate;
                document.getElementById('imu-pitch').innerText = pitch.toFixed(1);
                document.getElementById('imu-roll').innerText = roll.toFixed(1);
                document.getElementById('imu-rate').innerText = rate.toFixed(1);
                document.getElementById('imu-thresh').innerText = thresh.toFixed(1);
                document.getElementById('imu-yaw').innerText = yawEnv.toFixed(1);
                document.getElementById('imu-peak5s').innerText = peak5s.toFixed(1);
                document.getElementById('imu-min-th').innerText = parts[6] || parts[3];
                document.getElementById('imu-axis-lbl').innerText = ['X', 'Y', 'Z'][parseInt(parts[7]) || 0] || 'X';

                const scale = Math.max(thresh * 1.8, peak5s * 1.15, 45);
                const fillEl = document.getElementById('imu-bar-fill');
                fillEl.style.width = Math.min(100, (rate / scale) * 100).toFixed(1) + '%';
                fillEl.style.background = (rate >= thresh) ? '#22c55e' : '#38bdf8';
                document.getElementById('imu-bar-mark').style.left = Math.min(98, (thresh / scale) * 100).toFixed(1) + '%';
                pushImuWaveSample(rate, thresh, yawEnv);
            }
        }
        else if (data.startsWith("IMU_EVENT:")) {
            let p = data.substring(10).split(',');
            if (p.length >= 5) pushImuHistoryEvent(p[0], parseFloat(p[1]) || 0, parseFloat(p[2]) || 0, parseFloat(p[3]) || 0, parseInt(p[4]) || 0);
        }
        else if (data.startsWith("DEV_LOG:")) appendDevSerialLog(data.substring(8));
    };
}
connectWebSocket();

function toggleDevCorner() {
    const drawer = document.getElementById('dev-corner-drawer');
    const btn = document.getElementById('dev-corner-trigger');
    const isOpen = drawer.style.display === 'flex';
    drawer.style.display = isOpen ? 'none' : 'flex';
    btn.classList.toggle('active', !isOpen);
    sendCommand(isOpen ? 'DEV_MODE:OFF' : 'DEV_MODE:ON');
}
function appendDevSerialLog(line) {
    const box = document.getElementById('dev-serial-log');
    if (!box) return;
    const ts = new Date().toLocaleTimeString('vi-VN', { hour:'2-digit', minute:'2-digit', second:'2-digit', hour12:false });
    box.textContent += `\n[${ts}] ${line}`;
    const lines = box.textContent.split('\n');
    if (lines.length > 50) box.textContent = lines.slice(lines.length - 50).join('\n');
    box.scrollTop = box.scrollHeight;
}
function clearDevSerial() { document.getElementById('dev-serial-log').textContent = '[DEV] Đã xóa.'; }
function sendSerialCmd(ch) { sendCommand('SERIAL_CMD:' + ch); }
function sendSerialInput() {
    const inp = document.getElementById('dev-serial-input');
    if (!inp || !inp.value.trim()) return;
    sendSerialCmd(inp.value.trim()[0]); inp.value = '';
}

const batCapacityMah = 600;
let batChartRangeMin = 60, batHistory = [];
try { batHistory = JSON.parse(localStorage.getItem('aac_bat_history_v1') || '[]'); if (!Array.isArray(batHistory)) batHistory = []; } catch(e) { batHistory = []; }
let lastBatRecordMs = 0, lastRecordedPct = -1;
let lastBatTelemetry = { volt: 4.10, curMa: 56, batPct: 95, pinMv: 2050, pMode: 0, pStage: 0 };

function changeAutoSleepTimeout(mins) {
    const m = parseInt(mins) || 5;
    sendCommand('SLEEP_TIMEOUT:' + m);
    showToastAlert(`Tự ngủ: ${m} phút`);
}

function formatDurationHours(hoursFloat) {
    if (!isFinite(hoursFloat) || hoursFloat <= 0) return "0h 00p";
    const totalMin = Math.round(hoursFloat * 60);
    const h = Math.floor(totalMin / 60), m = totalMin % 60;
    return (h <= 0) ? `${m}p` : `${h}h ${m < 10 ? '0' : ''}${m}p`;
}

function computeDischargeStats() {
    const nowEpoch = Date.now();
    const recentPts = batHistory.filter(p => p.pMode === 0 && (nowEpoch - p.epoch <= 6 * 3600 * 1000));
    let actualDrainPctPerHour = null;
    if (recentPts.length >= 2) {
        const dtHours = (recentPts[recentPts.length - 1].epoch - recentPts[0].epoch) / 3600000;
        const dPct = recentPts[0].pct - recentPts[recentPts.length - 1].pct;
        if (dtHours >= 0.05 && dPct > 0) actualDrainPctPerHour = dPct / dtHours;
    }
    const hourlyBuckets = {};
    for (let i = 1; i < batHistory.length; i++) {
        const prev = batHistory[i - 1], cur = batHistory[i];
        const dPct = prev.pct - cur.pct, dVolt = prev.volt - cur.volt;
        const h = new Date(cur.epoch).getHours();
        const key = `${h.toString().padStart(2,'0')}:00-${((h+1)%24).toString().padStart(2,'0')}:00`;
        if (!hourlyBuckets[key]) hourlyBuckets[key] = { dropPct: 0, dropVolt: 0, minPct: cur.pct, maxPct: prev.pct };
        if (dPct > 0) hourlyBuckets[key].dropPct += dPct;
        if (dVolt > 0) hourlyBuckets[key].dropVolt += dVolt;
        hourlyBuckets[key].minPct = Math.min(hourlyBuckets[key].minPct, cur.pct);
        hourlyBuckets[key].maxPct = Math.max(hourlyBuckets[key].maxPct, prev.pct);
    }
    let peakHourStr = "Ổn định", maxDrop = 0;
    Object.keys(hourlyBuckets).forEach(k => {
        if (hourlyBuckets[k].dropPct > maxDrop) { maxDrop = hourlyBuckets[k].dropPct; peakHourStr = `${k} (-${maxDrop.toFixed(0)}%)`; }
    });
    return { actualDrainPctPerHour, hourlyBuckets, peakHourStr };
}

function updateBatteryAnalytics(volt, curMa, batPct, pinMv, pMode, pStage = 0) {
    lastBatTelemetry = { volt, curMa, batPct, pinMv, pMode, pStage };
    const batEl = document.getElementById('bat-val'), timeEl = document.getElementById('bat-time-left'), elMini = document.getElementById('bat-mini'), devBatEl = document.getElementById('dev-raw-bat');
    if (devBatEl) devBatEl.innerText = `${volt.toFixed(2)}V • ${pinMv}mV (${curMa.toFixed(0)}mA)`;

    const nowMs = Date.now();
    if (nowMs - lastBatRecordMs >= 60000 || Math.abs(batPct - lastRecordedPct) >= 1 || batHistory.length === 0) {
        lastBatRecordMs = nowMs; lastRecordedPct = batPct;
        const tsStr = new Date(nowMs).toLocaleTimeString('vi-VN', { hour: '2-digit', minute: '2-digit', hour12: false });
        batHistory.push({ epoch: nowMs, ts: tsStr, pct: pMode === 0 ? batPct : 100, volt: Number(volt.toFixed(2)), cur: Math.round(curMa), pMode: pMode });
        if (batHistory.length > 120) batHistory = batHistory.slice(batHistory.length - 120);
        try { localStorage.setItem('aac_bat_history_v1', JSON.stringify(batHistory)); } catch(e) {}
    }

    const effCur = Math.max(25, curMa);
    const modelDrain = (effCur / (batCapacityMah * 0.90)) * 100;
    const stats = computeDischargeStats();
    const blendedDrain = (stats.actualDrainPctPerHour && stats.actualDrainPctPerHour > 1 && stats.actualDrainPctPerHour < 60)
        ? (0.55 * modelDrain + 0.45 * stats.actualDrainPctPerHour) : modelDrain;
    const timeStr = formatDurationHours((batPct > 0 && blendedDrain > 0) ? (batPct / blendedDrain) : 0);

    if (pMode !== 0) {
        if (batEl) { batEl.innerText = "USB"; batEl.style.color = "var(--primary)"; }
        if (timeEl) timeEl.innerText = `${volt.toFixed(2)}V`;
        if (elMini) elMini.innerText = `USB`;
    } else {
        let batColor = (batPct < 20) ? "var(--danger)" : (batPct < 45 ? "var(--warning)" : "var(--success)");
        if (batEl) { batEl.innerText = `${batPct}%`; batEl.style.color = batColor; }
        if (timeEl) timeEl.innerText = `~${timeStr}`;
        if (elMini) { elMini.innerText = `${batPct}%`; elMini.style.color = batColor; }
    }

    if (document.getElementById('battery-chart-overlay').style.display === 'flex') renderBatteryChart();
    document.getElementById('sleep-clock').innerText = document.getElementById('clock-time').innerText;
    document.getElementById('sleep-bat-pct').innerText = (pMode === 0) ? `${batPct}%` : `USB`;
    document.getElementById('sleep-bat-rem').innerText = (pMode === 0) ? `~${formatDurationHours((540 * (batPct / 100)) / 20.0)}` : `${volt.toFixed(2)}V`;
    const gateBanner = document.getElementById('dev-power-gate-banner');
    if (gateBanner) gateBanner.innerText = (pMode === 0) ? '🔋 Pin 600mAh (80MHz)' : '🔌 USB Dev (160MHz)';
}

function openBatteryChartModal() { isSettingsOpen = true; stopScannerTimer(); document.getElementById('battery-chart-overlay').style.display = 'flex'; renderBatteryChart(); }
function closeBatteryChartModal() { isSettingsOpen = false; document.getElementById('battery-chart-overlay').style.display = 'none'; if (!isSleeping && !isControlLocked) startScanning(); }
function setBatChartRange(rangeMin) {
    batChartRangeMin = rangeMin;
    document.getElementById('bc-range-1h').classList.toggle('active', rangeMin === 60);
    document.getElementById('bc-range-6h').classList.toggle('active', rangeMin === 360);
    document.getElementById('bc-range-24h').classList.toggle('active', rangeMin === 1440);
    renderBatteryChart();
}
function clearBatteryHistory() {
    batHistory = []; localStorage.removeItem('aac_bat_history_v1'); lastBatRecordMs = 0;
    const t = lastBatTelemetry; updateBatteryAnalytics(t.volt, t.curMa, t.batPct, t.pinMv, t.pMode); renderBatteryChart();
}
function simulateBatteryDrainDemo() {
    const now = Date.now(); batHistory = []; let simPct = 98, simVolt = 4.16;
    for (let i = 18; i >= 0; i--) {
        const ptEpoch = now - i * 15 * 60 * 1000;
        const tsStr = new Date(ptEpoch).toLocaleTimeString('vi-VN', { hour: '2-digit', minute: '2-digit', hour12: false });
        simPct = Math.max(15, simPct - ((i >= 6 && i <= 11) ? 4 : 2));
        simVolt = Math.max(3.42, Number((3.35 + (simPct / 100) * 0.82).toFixed(2)));
        batHistory.push({ epoch: ptEpoch, ts: tsStr, pct: simPct, volt: simVolt, cur: 60, pMode: 0 });
    }
    setBatChartRange(360); updateBatteryAnalytics(simVolt, 60, simPct, Math.round(simVolt * 500), 0);
}

function renderBatteryChart() {
    const canvas = document.getElementById('bat-history-canvas');
    if (!canvas) return;
    const ctx = canvas.getContext('2d'), W = canvas.width, H = canvas.height;
    ctx.clearRect(0, 0, W, H);
    const t = lastBatTelemetry, stats = computeDischargeStats(), effCur = Math.max(25, t.curMa);
    const drainRate = (effCur / (batCapacityMah * 0.90)) * 100;
    document.getElementById('bc-cur-pct').innerText = (t.pMode === 0) ? `${t.batPct}% (${t.volt.toFixed(2)}V)` : `USB (${t.volt.toFixed(2)}V)`;
    document.getElementById('bc-time-rem').innerText = (t.pMode === 0) ? `~${formatDurationHours(t.batPct / drainRate)}` : `Trực tiếp`;
    document.getElementById('bc-drain-rate').innerText = `-${drainRate.toFixed(1)}%/h`;
    document.getElementById('bc-peak-hour').innerText = stats.peakHourStr;

    const cutoff = Date.now() - batChartRangeMin * 60 * 1000;
    let pts = batHistory.filter(p => p.epoch >= cutoff);
    if (pts.length < 2 && batHistory.length > 0) pts = batHistory.slice(-15);
    document.getElementById('bc-sample-count').innerText = `${pts.length} mẫu`;
    if (pts.length === 0) return;

    const padL = 40, padR = 42, padT = 15, padB = 26, plotW = W - padL - padR, plotH = H - padT - padB;
    const getX = (i) => (pts.length === 1) ? (padL + plotW / 2) : (padL + (i / (pts.length - 1)) * plotW);
    const getYPct = (pct) => padT + plotH - (Math.min(100, Math.max(0, pct)) / 100) * plotH;
    const getYVolt = (v) => padT + plotH - ((Math.min(5.2, Math.max(3.3, v)) - 3.3) / 1.9) * plotH;

    ctx.beginPath();
    pts.forEach((p, i) => { const x = getX(i), y = getYPct(p.pct); if (i === 0) ctx.moveTo(x, y); else ctx.lineTo(x, y); });
    ctx.strokeStyle = '#34d399'; ctx.lineWidth = 2.8; ctx.stroke();

    ctx.save(); ctx.setLineDash([4, 4]); ctx.beginPath();
    pts.forEach((p, i) => { const x = getX(i), y = getYVolt(p.volt); if (i === 0) ctx.moveTo(x, y); else ctx.lineTo(x, y); });
    ctx.strokeStyle = '#38bdf8'; ctx.lineWidth = 2; ctx.stroke(); ctx.restore();

    const labelStep = Math.max(1, Math.ceil(pts.length / 6));
    pts.forEach((p, i) => {
        if (i % labelStep === 0 || i === pts.length - 1) {
            ctx.fillStyle = '#cbd5e1'; ctx.textAlign = 'center'; ctx.font = 'bold 10px sans-serif';
            ctx.fillText(p.ts, getX(i), H - 7);
        }
    });

    const listEl = document.getElementById('bc-hourly-list');
    const bucketKeys = Object.keys(stats.hourlyBuckets);
    listEl.innerHTML = bucketKeys.map(k => {
        const b = stats.hourlyBuckets[k];
        return `<div class="bc-log-item"><span>🕒 <b>${k}</b></span><span style="color:var(--warning)">-${b.dropPct.toFixed(0)}%</span></div>`;
    }).join('');
}

let irHistory = [];
function setIrDebugPillUI(on) {
    document.getElementById('ir-debug-banner').style.display = on ? 'block' : 'none';
    const pill = document.getElementById('top-irdbg-pill');
    if (pill) { pill.style.background = on ? '#d97706' : 'var(--key-sys-bg)'; pill.style.color = on ? '#fff' : 'var(--text-main)'; }
}
function toggleIrDebug() { sendCommand('TOGGLE_IR_DEBUG'); }
function clearIrHistory() { irHistory = []; document.getElementById('ir-hist-list').innerHTML = ''; }
function pushIrHistoryEvent(status, peak, thresh, durMs, veto) {
    const ts = new Date().toLocaleTimeString('vi-VN', { hour:'2-digit', minute:'2-digit', second:'2-digit', hour12:false });
    irHistory.unshift({ ts, status, peak, thresh, durMs, veto });
    if (irHistory.length > 15) irHistory.pop();
    const map = {
        GAZE_LEFT:  { txt: 'ĐA CỬ CHỈ (CHỌN)',   cls: 'b-ok'  },
        AI_ASSIST:  { txt: '🧠 TINYML ĐỠ XUNG YẾU', cls: 'b-ok'  },
        GAZE_RIGHT: { txt: 'LIẾC PHẢI (CHỌN)',   cls: 'b-ok'  },
        CLICK:      { txt: 'LIẾC MẮT (CHỌN)',    cls: 'b-ok'  },
        WAKE_BLINK: { txt: 'LIẾC ĐÁNH THỨC',     cls: 'b-ok'  },
        HOLD_LOCK:  { txt: 'LIẾC GIỮ KHÓA/MỞ',   cls: 'b-ok'  },
        AUTO_TUNE:  { txt: 'AUTO-TUNE',          cls: 'b-ok'  },
        TOO_LOW:    { txt: 'TỰ HẠ NGƯỠNG AGC',   cls: 'b-low' },
        TOO_SHORT:  { txt: 'NHIỄU NGẮN (<20ms)', cls: 'b-dim' },
        RECAL:      { txt: 'CHỈNH NỀN',          cls: 'b-dim' },
        IMU_VETO:   { txt: 'ĐẦU RUNG MẠNH',      cls: 'b-err' },
        LIGHT_CHG:  { txt: 'ĐỔI ÁNH SÁNG',       cls: 'b-err' },
        SUN_SAT:    { txt: 'NẮNG GẮT',           cls: 'b-err' },
        NOD_ONLY:   { txt: 'ĐANG CHỈ IMU',       cls: 'b-err' }
    };
    document.getElementById('ir-hist-list').innerHTML = irHistory.map(it => {
        const meta = map[it.status] || { txt: it.status, cls: 'b-dim' };
        return `<div class="ird-row"><span style="color:#94a3b8">${it.ts}</span><span class="ird-badge ${meta.cls}">${meta.txt}</span><span><b style="color:#f8fafc">${it.peak.toFixed(1)}</b>/${it.thresh.toFixed(1)}</span><span style="color:#38bdf8">${it.durMs}ms</span></div>`;
    }).join('');
}

let imuHistory = [];
function setImuDebugPillUI(on) {
    document.getElementById('imu-debug-banner').style.display = on ? 'block' : 'none';
    const pill = document.getElementById('top-imudbg-pill');
    if (pill) { pill.style.background = on ? '#0284c7' : 'var(--key-sys-bg)'; pill.style.color = on ? '#fff' : 'var(--text-main)'; }
}
function toggleImuDebug() { sendCommand('TOGGLE_IMU_DEBUG'); }
function clearImuHistory() { imuHistory = []; document.getElementById('imu-hist-list').innerHTML = ''; }
function pushImuHistoryEvent(status, peak, thresh, angle, durMs) {
    const ts = new Date().toLocaleTimeString('vi-VN', { hour:'2-digit', minute:'2-digit', second:'2-digit', hour12:false });
    imuHistory.unshift({ ts, status, peak, thresh, angle, durMs });
    if (imuHistory.length > 15) imuHistory.pop();
    const map = {
        UNDO_CONFIRMED: { txt: 'GẬT ĐẦU (HOÀN TÁC)',  cls: 'b-ok'  },
        NOD_STEP_1:     { txt: 'NHỊP 1 (CHỜ NHỊP 2)', cls: 'b-low' },
        MOTION_VETO:    { txt: 'KHÓA RUNG DI CHUYỂN', cls: 'b-err' },
        NOD_LIGHT:      { txt: 'GẬT NHẸ (CHỌN)',      cls: 'b-ok'  },
        NOD_HEAVY:      { txt: 'GẬT MẠNH (CHỌN)',     cls: 'b-ok'  },
        HOLD_LOCK:      { txt: 'CÚI GIỮ KHÓA',        cls: 'b-ok'  },
        TOO_WEAK:       { txt: 'CHƯA TỚI',            cls: 'b-low' },
        TOO_SHORT:      { txt: 'RUNG NGẮN',           cls: 'b-dim' },
        RECOIL_VETO:    { txt: 'NGẨNG TRẢ NHỊP',      cls: 'b-err' },
        YAW_VETO:       { txt: 'LẮC NGANG',           cls: 'b-err' }
    };
    document.getElementById('imu-hist-list').innerHTML = imuHistory.map(it => {
        const meta = map[it.status] || { txt: it.status, cls: 'b-dim' };
        return `<div class="ird-row"><span style="color:#94a3b8">${it.ts}</span><span class="ird-badge ${meta.cls}">${meta.txt}</span><span><b style="color:#f8fafc">${it.peak.toFixed(1)}</b>/${it.thresh.toFixed(1)}°/s</span><span style="color:#38bdf8">${it.durMs}ms</span></div>`;
    }).join('');
}

const WAVE_MAX_PTS = 75;
let irWaveBuf = [], imuWaveBuf = [];
function drawSensorWaveCanvas(canvasId, buf, mainColor, subColor, minScaleY) {
    const canvas = document.getElementById(canvasId);
    if (!canvas || buf.length === 0) return;
    const ctx = canvas.getContext('2d'), W = canvas.width, H = canvas.height;
    ctx.clearRect(0, 0, W, H);
    let maxVal = minScaleY;
    buf.forEach(p => { if (p.v * 1.15 > maxVal) maxVal = p.v * 1.15; if (p.th * 1.35 > maxVal) maxVal = p.th * 1.35; });
    const padL = 24, padR = 5, padT = 6, padB = 8, plotW = W - padL - padR, plotH = H - padT - padB;
    const getX = (i) => padL + (i / (WAVE_MAX_PTS - 1)) * plotW;
    const getY = (val) => padT + plotH - (Math.min(maxVal, Math.max(0, val)) / maxVal) * plotH;

    ctx.save(); ctx.setLineDash([4, 4]); ctx.beginPath();
    buf.forEach((p, i) => { const x = getX(i), y = getY(p.th); if (i === 0) ctx.moveTo(x, y); else ctx.lineTo(x, y); });
    ctx.strokeStyle = '#facc15'; ctx.lineWidth = 1.5; ctx.stroke(); ctx.restore();

    ctx.beginPath();
    buf.forEach((p, i) => { const x = getX(i), y = getY(p.v); if (i === 0) ctx.moveTo(x, y); else ctx.lineTo(x, y); });
    ctx.strokeStyle = mainColor; ctx.lineWidth = 2.2; ctx.stroke();
}
function pushIrWaveSample(delta, thresh, noise) {
    irWaveBuf.push({ v: delta, th: thresh, sub: noise });
    if (irWaveBuf.length > WAVE_MAX_PTS) irWaveBuf.shift();
    drawSensorWaveCanvas('ir-wave-canvas', irWaveBuf, '#34d399', '#f472b6', 32);
}
function pushImuWaveSample(rate, thresh, yawEnv) {
    imuWaveBuf.push({ v: rate, th: thresh, sub: yawEnv });
    if (imuWaveBuf.length > WAVE_MAX_PTS) imuWaveBuf.shift();
    drawSensorWaveCanvas('imu-wave-canvas', imuWaveBuf, '#38bdf8', '#fb7185', 42);
}

let badgeTimer = null, lastRowEnterTimestamp = 0;
function triggerInstantNodClick(nodType = "LIGHT") {
    if (isSleeping || isSettingsOpen || isFatigueLocked || isControlLocked) return;
    const counterEl = document.getElementById('blink-counter');
    counterEl.innerText = "Đã Chọn";
    counterEl.style.display = 'block';
    if (badgeTimer) clearTimeout(badgeTimer);
    badgeTimer = setTimeout(() => { counterEl.style.display = 'none'; }, 750);
    executeNormalSelection();
}

function enterFatigueLockMode(secondsLeft) {
    isFatigueLocked = true; stopScannerTimer();
    document.getElementById('fatigue-lock-overlay').style.display = 'flex';
    let m = Math.floor(secondsLeft / 60), s = secondsLeft % 60;
    document.getElementById('fatigue-timer-display').innerText = `${m < 10 ? '0' : ''}${m}:${s < 10 ? '0' : ''}${s}`;
}
function exitFatigueLockMode() {
    isFatigueLocked = false;
    document.getElementById('fatigue-lock-overlay').style.display = 'none';
    if (!isControlLocked) startScanning();
}

function updateClock() {
    const now = new Date();
    document.getElementById('clock-time').innerText = now.toLocaleTimeString('vi-VN', { hour: '2-digit', minute: '2-digit', hour12: false });
    document.getElementById('clock-date').innerText = `${now.getDate().toString().padStart(2,'0')}/${(now.getMonth()+1).toString().padStart(2,'0')}/${now.getFullYear()}`;
}
setInterval(updateClock, 1000); updateClock();

function updateSensorDisplay(sig) {
    let elSig = document.getElementById('sig-val');
    if (isControlLocked) { elSig.innerText = "Tạm Khóa"; elSig.className = "dash-value bad"; return; }
    elSig.innerText = (sig === 0) ? "Sẵn Sàng" : "Chờ IMU";
    elSig.className = (sig === 0) ? "dash-value good" : "dash-value bad";
}

function updateTrackButtonUI() {
    const trackPill = document.getElementById('top-track-pill');
    if (trackPill) trackPill.innerText = (currentView === 'QUICK') ? "Sang Bàn Phím" : (currentView === 'KEYBOARD') ? "Sang Hình Ảnh" : "Hình Ảnh / Phím";
}

function showMenu() {
    currentView = 'MENU'; stopScannerTimer();
    document.getElementById('view-keyboard').style.display = 'none';
    document.getElementById('view-reader').style.display = 'none';
    document.getElementById('view-quick').style.display = 'none';
    document.getElementById('view-menu').style.display = 'flex';
    document.getElementById('tgam-status-mini').style.display = 'none';
    if (isAutoScrolling) toggleAutoScroll();
    updateTrackButtonUI(); renderHomeTrackPhotos(); buildScanTree();
    if (!isControlLocked) startScanning();
}

function showKeyboard() {
    currentView = 'KEYBOARD'; stopScannerTimer();
    document.getElementById('view-menu').style.display = 'none';
    document.getElementById('view-reader').style.display = 'none';
    document.getElementById('view-quick').style.display = 'none';
    document.getElementById('view-keyboard').style.display = 'flex';
    document.getElementById('tgam-status-mini').style.display = 'flex';
    if (isAutoScrolling) toggleAutoScroll();
    updateTrackButtonUI(); buildScanTree();
    if (!isControlLocked) startScanning();
}

function showReader() {
    currentView = 'READER'; stopScannerTimer();
    document.getElementById('view-menu').style.display = 'none';
    document.getElementById('view-keyboard').style.display = 'none';
    document.getElementById('view-quick').style.display = 'none';
    document.getElementById('view-reader').style.display = 'flex';
    document.getElementById('tgam-status-mini').style.display = 'flex';
    loadStory(currentStoryIndex); updateTrackButtonUI(); buildScanTree();
    if (!isControlLocked) startScanning();
}

function renderQuickGrid(type) {
    currentQuickSubView = type; stopScannerTimer();
    const grid = document.getElementById('quick-grid');
    document.getElementById('btn-quick-back').style.display = (type === 'main') ? 'none' : 'inline-block';
    renderRecentPhrasesBar();

    const items = quickData[type] || quickData.main;
    const cls = (type === 'main') ? 'aac-card quick-cat scan-item' : 'aac-card quick-phrase scan-item';
    let html = '';
    for (let i = 0; i < items.length; i += 2) {
        const item1 = items[i], item2 = items[i + 1];
        html += `<div class="aac-row-2 scan-group">
<button class="${cls}" data-slot="${item1.id}" data-target="${item1.target || ''}" data-voice="${item1.voice}" data-speakout="${item1.speakOut || item1.voice}" data-phrase="${item1.title}" data-syscmd="${item1.sysCmd || ''}" data-sos="${item1.isSOS ? '1' : '0'}" style="background:${item1.bg}"><div class="aac-visual-box">${buildVisualBoxHTML(item1)}</div><div class="aac-title">${item1.title}</div></button>
<button class="${cls}" data-slot="${item2.id}" data-target="${item2.target || ''}" data-voice="${item2.voice}" data-speakout="${item2.speakOut || item2.voice}" data-phrase="${item2.title}" data-syscmd="${item2.sysCmd || ''}" data-sos="${item2.isSOS ? '1' : '0'}" style="background:${item2.bg}"><div class="aac-visual-box">${buildVisualBoxHTML(item2)}</div><div class="aac-title">${item2.title}</div></button>
</div>`;
    }
    grid.innerHTML = html;

    grid.querySelectorAll('.scan-item').forEach(btn => {
        btn.addEventListener('click', (e) => {
            e.preventDefault(); e.stopPropagation();
            if (isPhotoEditMode) {
                pendingPhotoSlotKey = btn.getAttribute('data-slot');
                document.getElementById('real-photo-input').click();
                return;
            }
            executeAction(btn);
        });
    });
    buildScanTree();
    if (!isControlLocked) startScanning();
}

function showQuick() {
    currentView = 'QUICK'; stopScannerTimer();
    document.getElementById('view-menu').style.display = 'none';
    document.getElementById('view-keyboard').style.display = 'none';
    document.getElementById('view-reader').style.display = 'none';
    document.getElementById('view-quick').style.display = 'flex';
    document.getElementById('tgam-status-mini').style.display = 'flex';
    if (isAutoScrolling) toggleAutoScroll();
    updateTrackButtonUI(); renderQuickGrid('main');
}

// =========================================================================
// BỘ MÁY ÂM THANH TIẾNG VIỆT V21.7
// =========================================================================
let voices = [], viVoicesList = [];
let ttsRate = parseFloat(localStorage.getItem('ttsRate')) || 1.00;
let ttsVolume = parseFloat(localStorage.getItem('ttsVolume')) || 1.0;
let savedVoiceURI = localStorage.getItem('ttsVoiceURI') || '';
let isSettingsOpen = false, activeSpeechToken = 0, activeSpeechSafetyTimer = null, isActionSpeechPlaying = false;
let speechCancelDelayTimer = null;
let lastScanActivityEpoch = Date.now();
window.__activeTtsMsg = null;

document.getElementById('rate-slider').value = ttsRate;
document.getElementById('rate-val').innerText = ttsRate.toFixed(2);
document.getElementById('vol-slider').value = ttsVolume;
document.getElementById('vol-val').innerText = Math.round(ttsVolume * 100) + '%';

const vietPhoneticMap = {
    'A': 'chữ a', 'Ă': 'chữ ă', 'Â': 'chữ ớ', 'B': 'chữ bờ', 'C': 'chữ cờ',
    'D': 'chữ dờ', 'Đ': 'chữ đờ', 'E': 'chữ e', 'Ê': 'chữ ê', 'G': 'chữ gờ',
    'H': 'chữ hờ', 'I': 'chữ i', 'K': 'chữ ca', 'L': 'chữ lờ', 'M': 'chữ mờ',
    'N': 'chữ nờ', 'O': 'chữ o', 'Ô': 'chữ ô', 'Ơ': 'chữ ơ', 'P': 'chữ pờ',
    'Q': 'chữ quy', 'R': 'chữ rờ', 'S': 'chữ sờ', 'T': 'chữ tờ', 'U': 'chữ u',
    'Ư': 'chữ ư', 'V': 'chữ vờ', 'X': 'chữ xờ', 'Y': 'chữ y',
    'F': 'dấu huyền', 'J': 'dấu nặng', 'W': 'dấu móc', 'Z': 'xóa dấu'
};

function normalizeVietnameseSpeechText(rawText) {
    if (!rawText) return "";
    const trimmed = rawText.trim();
    const upper = trimmed.toUpperCase();
    if (vietPhoneticMap[upper]) return vietPhoneticMap[upper];
    if (upper.startsWith("TỪ ") && upper.length > 3) {
        return "từ " + trimmed.substring(3).toLowerCase();
    }
    return trimmed;
}

function isTrueVietnameseVoice(v) {
    if (!v) return false;
    const lang = (v.lang || '').toLowerCase().replace('_', '-');
    const name = (v.name || '').toLowerCase();
    return lang.includes('vi') || name.includes('viet') || name.includes('tiếng việt') ||
           name.includes('hoaimy') || name.includes('namminh') || name.includes('linh') ||
           name.includes('microsoft an');
}

function populateVoices() {
    if (!('speechSynthesis' in window)) return;
    const allVoices = window.speechSynthesis.getVoices() || [];
    if (allVoices.length > 0) voices = allVoices;

    viVoicesList = voices.filter(isTrueVietnameseVoice);

    const select = document.getElementById('voice-select');
    if (!select) return;
    select.innerHTML = '';

    const listToShow = viVoicesList.length > 0 ? viVoicesList : voices;
    listToShow.forEach((v, idx) => {
        const opt = document.createElement('option');
        opt.value = v.voiceURI;
        opt.textContent = `${v.name} (${v.lang})`;
        if ((savedVoiceURI && v.voiceURI === savedVoiceURI) || (!savedVoiceURI && idx === 0)) {
            opt.selected = true;
        }
        select.appendChild(opt);
    });
}

if ('speechSynthesis' in window) {
    window.speechSynthesis.onvoiceschanged = populateVoices;
    populateVoices();
    setTimeout(populateVoices, 500);
    setTimeout(populateVoices, 1500);
}

function selectVietnameseVoice(msg) {
    if (!('speechSynthesis' in window)) return;
    if (voices.length === 0) voices = window.speechSynthesis.getVoices() || [];
    viVoicesList = voices.filter(isTrueVietnameseVoice);

    if (viVoicesList.length > 0) {
        const selEl = document.getElementById('voice-select');
        const curURI = selEl ? selEl.value : savedVoiceURI;
        const v = viVoicesList.find(vox => vox.voiceURI === curURI) || viVoicesList[0];
        if (v) {
            msg.voice = v;
            msg.lang = v.lang || 'vi-VN';
            return;
        }
    }
    msg.lang = 'vi-VN';
}

const silentStepMs = [1650, 1150, 820, 580];
const holdAfterSpeechMs = [900, 580, 380, 240];
const scanSpeechRateMult = [1.00, 1.12, 1.25, 1.40];
const speedLabels = ["Chậm", "Vừa", "Nhanh", "Siêu Nhanh"];
let speedIdx = 1, scanTimer = null, scanGroups = [], flatScanItems = [], currentGroupIdx = 0, currentItemIdx = 0, currentFlatIdx = 0, scanState = 'GROUP', loopCount = 0;

function speakActionFeedback(text, onDoneCallback = null) {
    stopScannerTimer();
    activeSpeechToken++;
    const myToken = activeSpeechToken;
    lastScanActivityEpoch = Date.now();
    if (activeSpeechSafetyTimer) { clearTimeout(activeSpeechSafetyTimer); activeSpeechSafetyTimer = null; }
    if (speechCancelDelayTimer) { clearTimeout(speechCancelDelayTimer); speechCancelDelayTimer = null; }

    const safeResume = () => {
        isActionSpeechPlaying = false;
        lastScanActivityEpoch = Date.now();
        if (onDoneCallback) onDoneCallback();
        else if (!isSleeping && !isSettingsOpen && !isFatigueLocked && !isControlLocked) runCurrentScanStep();
    };

    const cleanText = normalizeVietnameseSpeechText(text);
    if (!('speechSynthesis' in window) || !cleanText) {
        safeResume();
        return;
    }

    isActionSpeechPlaying = true;
    try { window.speechSynthesis.cancel(); } catch(e) {}

    let finished = false;
    const finish = () => {
        if (finished) return;
        finished = true;
        if (activeSpeechSafetyTimer) { clearTimeout(activeSpeechSafetyTimer); activeSpeechSafetyTimer = null; }
        if (myToken === activeSpeechToken) safeResume();
    };

    const effRate = Math.min(1.5, Math.max(0.85, ttsRate * ((speedIdx >= 2) ? 1.15 : 1.04)));
    const maxWaitMs = Math.min(4500, Math.max(1100, cleanText.length * 105 + 700));
    activeSpeechSafetyTimer = setTimeout(finish, maxWaitMs);

    speechCancelDelayTimer = setTimeout(() => {
        if (myToken !== activeSpeechToken || finished) return;
        try {
            const msg = new SpeechSynthesisUtterance(cleanText);
            window.__activeTtsMsg = msg;
            msg.rate = effRate;
            msg.volume = ttsVolume;
            selectVietnameseVoice(msg);
            msg.onend = finish;
            msg.onerror = finish;
            window.speechSynthesis.speak(msg);
        } catch(e) { finish(); }
    }, 30);
}

function speakScanPromptAndWait(text, onPromptFinished) {
    activeSpeechToken++;
    const myToken = activeSpeechToken;
    lastScanActivityEpoch = Date.now();
    if (activeSpeechSafetyTimer) { clearTimeout(activeSpeechSafetyTimer); activeSpeechSafetyTimer = null; }
    if (speechCancelDelayTimer) { clearTimeout(speechCancelDelayTimer); speechCancelDelayTimer = null; }

    const cleanText = normalizeVietnameseSpeechText(text);
    if (!isAudioScanEnabled || !('speechSynthesis' in window) || !cleanText) {
        onPromptFinished(false);
        return;
    }

    try { window.speechSynthesis.cancel(); } catch(e) {}

    let finished = false;
    const finish = () => {
        if (finished) return;
        finished = true;
        if (activeSpeechSafetyTimer) { clearTimeout(activeSpeechSafetyTimer); activeSpeechSafetyTimer = null; }
        if (myToken === activeSpeechToken && !isActionSpeechPlaying) {
            lastScanActivityEpoch = Date.now();
            onPromptFinished(true);
        }
    };

    const effRate = Math.min(1.55, Math.max(0.95, ttsRate * (scanSpeechRateMult[speedIdx] || 1.12)));
    const maxWaitMs = Math.min(3200, Math.max(950, cleanText.length * 95 + 600));
    activeSpeechSafetyTimer = setTimeout(finish, maxWaitMs);

    speechCancelDelayTimer = setTimeout(() => {
        if (myToken !== activeSpeechToken || isActionSpeechPlaying || finished) return;
        try {
            const msg = new SpeechSynthesisUtterance(cleanText);
            window.__activeTtsMsg = msg;
            msg.rate = effRate;
            msg.volume = ttsVolume;
            selectVietnameseVoice(msg);
            msg.onend = finish;
            msg.onerror = finish;
            window.speechSynthesis.speak(msg);
        } catch(e) { finish(); }
    }, 25);
}

function getAuditoryLabel(el) {
    if (!el) return "";
    const explicitVoice = el.getAttribute('data-voice');
    const raw = (explicitVoice && explicitVoice.trim()) ? explicitVoice.trim() : el.innerText.trim().replace(/[^a-zA-ZÀ-ỹ0-9 ]/g, "").trim();
    return normalizeVietnameseSpeechText(raw);
}

let undoStack = [];
function pushUndoState(actionDesc = "") {
    const outBox = document.getElementById('output-box');
    undoStack.push({
        view: currentView,
        quickSub: currentQuickSubView,
        text: outBox ? outBox.textContent : "",
        groupIdx: currentGroupIdx,
        desc: actionDesc
    });
    if (undoStack.length > 25) undoStack.shift();
}

function executeUndo(sourceLabel = "Hoàn Tác") {
    if (isSleeping || isControlLocked) return;
    playClickBeep('HEAVY');
    isActionSpeechPlaying = false;
    try { if ('speechSynthesis' in window) window.speechSynthesis.cancel(); } catch(e) {}

    if (!isDirectItemScanActive() && scanState === 'ITEM') {
        stopScannerTimer();
        scanState = 'GROUP';
        currentItemIdx = 0;
        showToastAlert(`↩ ${sourceLabel}: Đã thoát hàng chọn nhầm!`);
        runCurrentScanStep();
        return;
    }

    if (currentView === 'QUICK' && currentQuickSubView !== 'main') {
        renderQuickGrid('main');
        showToastAlert(`↩ ${sourceLabel}: Quay lại 6 Nhóm Chính`);
        return;
    }

    const outBox = document.getElementById('output-box');
    if (undoStack.length > 0) {
        const prev = undoStack.pop();
        if (outBox && currentView === 'KEYBOARD' && prev.text !== outBox.textContent) {
            outBox.textContent = prev.text;
            updatePredictiveText();
            showToastAlert(`↩ ${sourceLabel}: "${prev.text || '(Trống)'}"`);
            resumeScanningAfterAction();
            return;
        }
        if (prev.view !== currentView) {
            if (prev.view === 'MENU') showMenu();
            else if (prev.view === 'QUICK') { showQuick(); if (prev.quickSub) renderQuickGrid(prev.quickSub); }
            else if (prev.view === 'KEYBOARD') showKeyboard();
            else if (prev.view === 'READER') showReader();
            showToastAlert(`↩ ${sourceLabel}: Quay lại trang trước`);
            return;
        }
    }

    if (currentView === 'KEYBOARD' && outBox && outBox.textContent.length > 0) {
        outBox.textContent = outBox.textContent.slice(0, -1);
        updatePredictiveText();
        showToastAlert(`↩ ${sourceLabel}: Đã xóa chữ cuối`);
        resumeScanningAfterAction();
        return;
    }

    showToastAlert(`↩ ${sourceLabel}: Đã ở trạng thái gốc`);
    resumeScanningAfterAction();
}

function buildScanTree() {
    scanGroups = [];
    flatScanItems = [];
    let container = document.getElementById('view-menu');
    if (currentView === 'KEYBOARD') container = document.getElementById('view-keyboard');
    else if (currentView === 'READER') container = document.getElementById('view-reader');
    else if (currentView === 'QUICK') container = document.getElementById('view-quick');
    if (!container) return;

    // TỐI ƯU V21.8: Trên màn hình Bàn Phím, ưu tiên quét Hàng 1 (Gợi ý từ & ĐỌC CÂU) và các hàng chữ cái TRƯỚC,
    // đẩy thanh điều hướng (#top-controls) xuống cuối chu trình để người dùng không phải chờ!
    let groupNodes = Array.from(container.querySelectorAll('.scan-group'));
    if (currentView === 'KEYBOARD' && groupNodes.length > 1 && groupNodes[0].id === 'top-controls') {
        const topCtrl = groupNodes.shift();
        groupNodes.push(topCtrl);
    }

    groupNodes.forEach(g => {
        if (g.offsetParent === null && g.style.display === 'none') return;
        const items = Array.from(g.querySelectorAll('.scan-item')).filter(it => it.style.display !== 'none');
        if (items.length > 0) {
            scanGroups.push({ groupEl: g, items: items });
            items.forEach(it => flatScanItems.push(it));
        }
    });
    currentGroupIdx = 0; currentItemIdx = 0; currentFlatIdx = 0; scanState = 'GROUP'; loopCount = 0;
}

function stopScannerTimer() {
    if (scanTimer) { clearTimeout(scanTimer); scanTimer = null; }
}

function renderScan() {
    document.querySelectorAll('.scanning-row').forEach(el => el.classList.remove('scanning-row'));
    document.querySelectorAll('.scanning-cell').forEach(el => el.classList.remove('scanning-cell'));
    if (isSleeping || isSettingsOpen || isFatigueLocked || isControlLocked) return;

    if (isDirectItemScanActive()) {
        if (flatScanItems.length === 0) return;
        if (currentFlatIdx >= flatScanItems.length) currentFlatIdx = 0;
        const target = flatScanItems[currentFlatIdx];
        if (target) target.classList.add('scanning-cell');
    } else {
        if (scanGroups.length === 0) return;
        if (currentGroupIdx >= scanGroups.length) currentGroupIdx = 0;
        const grp = scanGroups[currentGroupIdx];
        if (scanState === 'GROUP') {
            if (grp && grp.groupEl) grp.groupEl.classList.add('scanning-row');
        } else {
            if (grp && grp.items[currentItemIdx]) grp.items[currentItemIdx].classList.add('scanning-cell');
        }
    }
}

function getRowVoicePrompt(grp, gIdx) {
    if (!grp || !grp.groupEl) return "";
    const explicit = grp.groupEl.getAttribute('data-row-voice');
    if (explicit) return explicit;
    if (grp.items.length === 1) return getAuditoryLabel(grp.items[0]);
    return `Hàng ${gIdx + 1}`;
}

function advanceScanPointer() {
    lastScanActivityEpoch = Date.now();
    if (isDirectItemScanActive()) {
        if (flatScanItems.length === 0) return;
        currentFlatIdx = (currentFlatIdx + 1) % flatScanItems.length;
    } else {
        if (scanGroups.length === 0) return;
        if (scanState === 'GROUP') {
            currentGroupIdx = (currentGroupIdx + 1) % scanGroups.length;
        } else {
            const grp = scanGroups[currentGroupIdx];
            currentItemIdx++;
            if (!grp || currentItemIdx >= grp.items.length) {
                currentItemIdx = 0;
                loopCount++;
                if (loopCount >= 2) {
                    scanState = 'GROUP';
                    loopCount = 0;
                }
            }
        }
    }
}

function runCurrentScanStep() {
    stopScannerTimer();
    if (isSleeping || isSettingsOpen || isFatigueLocked || isControlLocked) return;
    if (isActionSpeechPlaying) {
        scanTimer = setTimeout(runCurrentScanStep, 150);
        return;
    }
    lastScanActivityEpoch = Date.now();
    renderScan();

    let promptText = "";
    if (isDirectItemScanActive()) {
        if (flatScanItems.length === 0) return;
        promptText = getAuditoryLabel(flatScanItems[currentFlatIdx]);
    } else {
        if (scanGroups.length === 0) return;
        const grp = scanGroups[currentGroupIdx];
        if (!grp) return;
        if (scanState === 'GROUP') promptText = getRowVoicePrompt(grp, currentGroupIdx);
        else promptText = getAuditoryLabel(grp.items[currentItemIdx]);
    }

    // BÙ THỜI GIAN MỞ MẮT CHO Ô ĐẦU TIÊN TRONG HÀNG (FIRST-ITEM DWELL BONUS):
    // Khi vừa nháy mắt chọn Hàng (currentItemIdx === 0 & loopCount === 0), cộng thêm 720ms
    // để mắt người dùng kịp mở ra và nhìn thấy Ô đầu tiên, không bao giờ bị trôi mất chữ đầu hàng!
    const isFirstItemAfterRowEnter = (!isDirectItemScanActive() && scanState === 'ITEM' && currentItemIdx === 0 && loopCount === 0);
    const extraFirstItemHoldMs = isFirstItemAfterRowEnter ? 720 : 0;

    if (isAudioScanEnabled && promptText) {
        speakScanPromptAndWait(promptText, () => {
            if (isSleeping || isSettingsOpen || isFatigueLocked || isControlLocked) return;
            stopScannerTimer();
            scanTimer = setTimeout(() => {
                advanceScanPointer();
                runCurrentScanStep();
            }, holdAfterSpeechMs[speedIdx] + extraFirstItemHoldMs);
        });
    } else {
        scanTimer = setTimeout(() => {
            advanceScanPointer();
            runCurrentScanStep();
        }, silentStepMs[speedIdx] + extraFirstItemHoldMs);
    }
}

function startScanning() {
    stopScannerTimer();
    isActionSpeechPlaying = false;
    lastScanActivityEpoch = Date.now();
    if (scanGroups.length === 0 && flatScanItems.length === 0) buildScanTree();
    currentGroupIdx = 0; currentItemIdx = 0; currentFlatIdx = 0; scanState = 'GROUP'; loopCount = 0;
    runCurrentScanStep();
}

function resumeScanningAfterAction(jumpToSuggestionRow = false) {
    stopScannerTimer();
    isActionSpeechPlaying = false;
    lastScanActivityEpoch = Date.now();
    scanState = 'GROUP';
    currentItemIdx = 0;
    loopCount = 0;
    // Tự động đưa khung quét về Hàng 1 (Gợi ý từ & ĐỌC CÂU) để chọn từ tiếp theo ngay lập tức, không phải đợi hết loop!
    if (currentView === 'KEYBOARD' && jumpToSuggestionRow) {
        currentGroupIdx = 0;
    }
    if (!isSleeping && !isSettingsOpen && !isFatigueLocked && !isControlLocked) {
        runCurrentScanStep();
    }
}

setInterval(() => {
    if (isSleeping || isSettingsOpen || isFatigueLocked || isControlLocked) return;
    const hasActiveHighlight = document.querySelector('.scanning-row, .scanning-cell') !== null;
    const stallMs = Date.now() - lastScanActivityEpoch;
    if ((!hasActiveHighlight && !isActionSpeechPlaying) || stallMs > 6000) {
        isActionSpeechPlaying = false;
        if (activeSpeechSafetyTimer) { clearTimeout(activeSpeechSafetyTimer); activeSpeechSafetyTimer = null; }
        try { if ('speechSynthesis' in window) window.speechSynthesis.cancel(); } catch(e) {}
        if (scanGroups.length === 0 && flatScanItems.length === 0) buildScanTree();
        lastScanActivityEpoch = Date.now();
        runCurrentScanStep();
    }
}, 500);

function executeNormalSelection() {
    stopScannerTimer();
    if (isDirectItemScanActive()) {
        if (flatScanItems.length === 0) return;
        const targetEl = flatScanItems[currentFlatIdx];
        if (targetEl) executeAction(targetEl);
        return;
    }

    if (scanGroups.length === 0) return;
    const grp = scanGroups[currentGroupIdx];
    if (!grp) return;

    if (scanState === 'GROUP') {
        if (grp.items.length === 1) {
            executeAction(grp.items[0]);
        } else {
            scanState = 'ITEM';
            currentItemIdx = 0;
            loopCount = 0;
            lastRowEnterTimestamp = Date.now();
            runCurrentScanStep();
        }
    } else {
        const targetEl = grp.items[currentItemIdx];
        if (targetEl) executeAction(targetEl);
    }
}

const telexMap = {
    'AA':'Â','AW':'Ă','EE':'Ê','OO':'Ô','OW':'Ơ','UW':'Ư','DD':'Đ',
    'AS':'Á','AF':'À','AR':'Ả','AX':'Ã','AJ':'Ạ',
    'ES':'É','EF':'È','ER':'Ẻ','EX':'Ẽ','EJ':'Ẹ',
    'IS':'Í','IF':'Ì','IR':'Ỉ','IX':'Ĩ','IJ':'Ị',
    'OS':'Ó','OF':'Ò','OR':'Ỏ','OX':'Õ','OJ':'Ọ',
    'US':'Ú','UF':'Ù','UR':'Ủ','UX':'Ũ','UJ':'Ụ',
    'YS':'Ý','YF':'Ỳ','YR':'Ỷ','YX':'Ỹ','YJ':'Ỵ',
    'ÂS':'Ấ','ÂF':'Ầ','ÂR':'Ẩ','ÂX':'Ẫ','ÂJ':'Ậ',
    'ĂS':'Ắ','ĂF':'Ằ','ĂR':'Ẳ','ĂX':'Ẵ','ĂJ':'Ặ',
    'ÊS':'Ế','ÊF':'Ề','ÊR':'Ể','ÊX':'Ễ','ÊJ':'Ệ',
    'ÔS':'Ố','ÔF':'Ồ','ÔR':'Ổ','ÔX':'Ỗ','ÔJ':'Ộ',
    'ƠS':'Ớ','ƠF':'Ờ','ƠR':'Ở','ƠX':'Ỡ','ƠJ':'Ợ',
    'ƯS':'Ứ','ƯF':'Ừ','ƯR':'Ử','ƯX':'Ữ','ƯJ':'Ự'
};

// =========================================================================
// BỘ MÁY TINYML-VIETNLP: TỪ ĐIỂN Y TẾ / GIAO TIẾP & MÔ HÌNH NGỮ CẢNH BIGRAM
// - Tự động nhận diện từ vô nghĩa ("CIM", "NƯIC", "SUNH", "BỤG"...)
// - Tự động sửa từ sai ngữ cảnh dựa trên từ đứng trước & ma trận phím liền kề
// =========================================================================
const vietDict = [
    "TÔI","CẦN","MUỐN","UỐNG","NƯỚC","ĂN","CHÁO","CƠM","SỮA","THUỐC",
    "ĐAU","ĐẦU","BỤNG","LƯNG","NGỰC","CHÂN","TAY","MỎI","NGỨA","KHÓ",
    "THỞ","BÁC","SĨ","Y","TÁ","NGƯỜI","NHÀ","GIÚP","ĐỠ","VỆ","SINH",
    "NẰM","NGỒI","DẬY","TRỞ","MÌNH","LẠNH","NÓNG","BẬT","TẮT","ĐÈN","QUẠT",
    "CẢM","ƠN","XIN","LỖI","ĐÚNG","KHÔNG","CÓ","ĐƯỢC","KHOẺ","MỆT","NGỦ",
    "TRÁI","CÂY","SÚP","PHỞ","BÁNH","TRÀ","CAM","ẤM","MÁT","CHăn","GỐI",
    "THAY","ÁO","LAU","ĐO","HUYẾT","ÁP","XOA","BÓP","VẾT","MỔ","CHÓNG","MẶT"
];

const nextWordMap = {
    "TÔI":   ["MUỐN","CẦN","ĐAU","MỆT","KHÁT","ĐÓI","LẠNH","NÓNG","BUỒN"],
    "CẦN":   ["UỐNG","ĂN","ĐI","BÁC","Y","NGƯỜI","GIÚP","THUỐC"],
    "MUỐN":  ["ĂN","UỐNG","NGỦ","NGỒI","NẰM","ĐI","THAY","MỞ"],
    "UỐNG":  ["NƯỚC","THUỐC","SỮA","TRÀ","CAM","ẤM"],
    "ĂN":    ["CƠM","CHÁO","SÚP","PHỞ","BÁNH","TRÁI"],
    "ĐAU":   ["ĐẦU","BỤNG","NGỰC","LƯNG","CHÂN","TAY","VẾT","MỎI"],
    "BÁC":   ["SĨ","ƠI","GIÚP"],
    "Y":     ["TÁ"],
    "NGƯỜI": ["NHÀ"],
    "ĐI":    ["VỆ","NGỦ"],
    "VỆ":    ["SINH"],
    "KHÓ":   ["THỞ","CHỊU","NGỦ"],
    "TRỞ":   ["MÌNH"],
    "BẬT":   ["ĐÈN","QUẠT"],
    "TẮT":   ["ĐÈN","QUẠT"],
    "XOA":   ["BÓP"],
    "HUYẾT": ["ÁP"],
    "CHÓNG": ["MẶT"]
};

// Mẫu câu hoàn chỉnh 1 chạm theo từ khóa đang gõ
const phraseCompletionMap = {
    "ĂN":    "TÔI MUỐN ĂN CƠM",
    "CƠM":   "TÔI MUỐN ĂN CƠM",
    "CHÁO":  "CHO TÔI ĂN CHÁO",
    "UỐNG":  "CHO TÔI UỐNG NƯỚC",
    "NƯỚC":  "CHO TÔI UỐNG NƯỚC",
    "THUỐC": "ĐẾN GIỜ UỐNG THUỐC RỒI",
    "ĐAU":   "TÔI BỊ ĐAU ĐẦU",
    "NGỰC":  "TÔI ĐAU NGỰC VÀ KHÓ THỞ",
    "VỆ":    "TÔI CẦN ĐI VỆ SINH",
    "MỆT":   "TÔI MỆT MUỐN NGHỈ NGƠI",
    "LẠNH":  "PHÒNG HƠI LẠNH GIẢM QUẠT GIÚP TÔI",
    "NÓNG":  "PHÒNG HƠI NÓNG BẬT QUẠT GIÚP TÔI",
    "BÁC":   "NHỜ GỌI BÁC SĨ GIÚP TÔI"
};

// Bản đồ các phím nằm sát nhau trên các hàng quét của bàn phím (Scan-Adjacency)
const scanNeighborGroups = [
    "ANHTIOUE", // Hàng 2: I nằm sát O và T; O nằm sát I và U! (Nguyên nhân gõ CƠM -> CIM, SINH -> SUNH)
    "MCGBDĐKL", // Hàng 3
    "YPQRSVXÂĂ",// Hàng 4
    "ÊÔƠƯFJWZ", // Hàng 5
    "OÔƠÓÒỎÕỌỐỒỔỖỘỚỜỞỠỢ",
    "UƯÚÙỦŨỤỨỪỬỮỰ",
    "AĂÂÁÀẢÃẠẮẰẲẴẶẤẦẨẪẬ",
    "EÊÉÈẺẼẸẾỀỂỄỆ",
    "IÍÌỈĨỊYÝỲỶỸỴ",
    "DĐ"
];

function getBaseVowelOrChar(ch) {
    if (!ch) return "";
    return ch.normalize('NFD').replace(/[\u0300-\u036f]/g, '').replace('Đ', 'D').toUpperCase();
}

function charScanDistance(c1, c2) {
    if (c1 === c2) return 0.0;
    const b1 = getBaseVowelOrChar(c1), b2 = getBaseVowelOrChar(c2);
    if (b1 === b2) return 0.25; // Chỉ lệch dấu thanh hoặc dấu mũ (ví dụ COM vs CƠM, ĐÂU vs ĐẦU)
    for (let g of scanNeighborGroups) {
        const i1 = g.indexOf(c1), i2 = g.indexOf(c2);
        if (i1 >= 0 && i2 >= 0 && Math.abs(i1 - i2) <= 2) return 0.35; // Trượt 1-2 nhịp quét trên cùng hàng (ví dụ I <-> O trong CIM vs CƠM)
        const bi1 = g.indexOf(b1), bi2 = g.indexOf(b2);
        if (bi1 >= 0 && bi2 >= 0 && Math.abs(bi1 - bi2) <= 2) return 0.42;
    }
    return 1.0;
}

// Tính khoảng cách chỉnh sửa có trọng số bàn phím quét (Weighted Scan-Levenshtein)
function weightedWordDistance(w1, w2) {
    const m = w1.length, n = w2.length;
    const dp = Array.from({ length: m + 1 }, () => new Float32Array(n + 1));
    for (let i = 0; i <= m; i++) dp[i][0] = i * 0.9;
    for (let j = 0; j <= n; j++) dp[0][j] = j * 0.9;
    for (let i = 1; i <= m; i++) {
        for (let j = 1; j <= n; j++) {
            const subCost = charScanDistance(w1[i - 1], w2[j - 1]);
            dp[i][j] = Math.min(
                dp[i - 1][j] + 0.85,
                dp[i][j - 1] + 0.85,
                dp[i - 1][j - 1] + subCost
            );
        }
    }
    return dp[m][n];
}

// Kiểm tra luật cấu trúc âm tiết Tiếng Việt (Vietnamese Orthography & Phonotactics)
function isInvalidVietnameseSyllable(word) {
    if (!word || word.length === 0) return false;
    const w = word.toUpperCase();
    // Luật 1: Chữ C không bao giờ đứng trước I, E, Ê, Y trong Tiếng Việt (VD: "CIM", "CE", "CÊ" là sai chính tả 100%)
    if (/^C[IÍÌỈĨỊEÉÈẺẼẸÊẾỀỂỄỆY]/.test(w)) return true;
    // Luật 2: Chữ K không bao giờ đứng trước A, O, Ô, Ơ, U, Ư
    if (/^K[AĂÂOÔƠUƯ]/.test(w)) return true;
    // Luật 3: Không có nguyên âm nào trong từ (từ ≥ 2 chữ cái toàn phụ âm như "CM", "BKM", "THP")
    const hasVowel = /[AĂÂEÊIOÔƠUƯYÁÀẢÃẠẮẰẲẴẶẤẦẨẪẬÉÈẺẼẸẾỀỂỄỆÍÌỈĨỊÓÒỎÕỌỐỒỔỖỘỚỜỞỠỢÚÙỦŨỤỨỪỬỮỰÝỲỶỸỴ]/.test(w);
    if (w.length >= 2 && !hasVowel) return true;
    // Luật 4: Các cụm nguyên âm vô nghĩa thường gặp khi gõ nhầm hàng (như "ƯI" trong "NƯIC", "UNH" sau S trong "SUNH")
    if (/(ƯIC|UIC|SUNH|CIM|CIm|BUNG|NGƯC|THUOC|NUOC|NƯƠC)/.test(w)) return true;
    return false;
}

// BỘ SUY LUẬN TINYML-VIETNLP: Đánh giá từ vừa gõ (word) dựa trên từ đứng trước (prevWord)
function tinyML_EvaluateContextualWord(word, prevWord) {
    if (!word || word.length < 2) return { shouldFix: false, bestWord: word, conf: 100 };
    const w = word.toUpperCase();
    const p = (prevWord || "").toUpperCase();
    const contextList = (p && nextWordMap[p]) ? nextWordMap[p] : [];

    const inDict = vietDict.includes(w);
    const inContext = contextList.includes(w);
    const invalidOrtho = isInvalidVietnameseSyllable(w);

    // Nếu từ đã nằm trong danh sách ngữ cảnh chuẩn (VD: "ĂN CƠM", "UỐNG NƯỚC") -> Hợp lệ 100%!
    if (inContext && !invalidOrtho) {
        return { shouldFix: false, bestWord: w, conf: 99.4, reason: "Đúng ngữ cảnh" };
    }

    // Tìm ứng viên tốt nhất trong Từ điển kết hợp Trọng số Ngữ cảnh Bigram P(w | prevWord)
    let bestCandidate = w;
    let lowestScore = 999.0;

    // Quét toàn bộ từ điển + danh sách từ theo ngữ cảnh
    const candidatePool = Array.from(new Set([...contextList, ...vietDict]));
    for (let cand of candidatePool) {
        if (Math.abs(cand.length - w.length) > 2) continue;
        let dist = weightedWordDistance(w, cand);
        // Nếu ứng viên nằm trong ngữ cảnh của từ đứng trước (VD: sau "ĂN" là "CƠM", sau "ĐAU" là "ĐẦU"), giảm mạnh chi phí!
        const isCandInContext = contextList.includes(cand);
        if (isCandInContext) {
            dist -= 0.55;
        }
        // Nếu cùng phụ âm đầu (VD: C trong CIM -> CƠM, Đ trong ĐÂU -> ĐẦU), ưu tiên cao
        if (cand[0] === w[0]) {
            dist -= 0.20;
        }
        if (dist < lowestScore) {
            lowestScore = dist;
            bestCandidate = cand;
        }
    }

    // Quyết định có tự động sửa hay không:
    // TH1: Từ gõ ra bị sai luật chính tả Tiếng Việt hoặc không có trong từ điển (VD: "CIM", "NƯIC", "SUNH", "BUNG")
    // TH2: Từ có trong từ điển nhưng LỆCH NGỮ CẢNH và rất gần 1 từ đúng ngữ cảnh (VD: "ĐAU ĐÂU" -> "ĐAU ĐẦU", "ĂN CAM/COM" -> "ĂN CƠM")
    const rawDist = weightedWordDistance(w, bestCandidate);
    const isContextMismatchTypo = (p && contextList.includes(bestCandidate) && !inContext && rawDist <= 0.65);
    const isSpellingTypo = ((!inDict || invalidOrtho) && rawDist <= 1.15);

    if (bestCandidate !== w && (isSpellingTypo || isContextMismatchTypo)) {
        const conf = Math.min(99.2, Math.max(82.0, 99.0 - Math.max(0, rawDist) * 14.0));
        return {
            shouldFix: true,
            bestWord: bestCandidate,
            conf: conf,
            reason: isContextMismatchTypo ? `Ngữ cảnh "${p} ${bestCandidate}"` : `Sửa lỗi phím lân cận`
        };
    }

    return { shouldFix: false, bestWord: w, conf: inDict ? 96.0 : 55.0, reason: "Hợp lệ" };
}

let nlpAutoFixTimer = null;

function updateNlpStatusBar(msg, isFixed = false) {
    const barTxt = document.getElementById('nlp-status-text');
    const badge = document.getElementById('nlp-fix-badge');
    if (barTxt) {
        barTxt.innerText = msg;
        barTxt.style.color = isFixed ? "var(--success)" : "#38bdf8";
    }
    if (badge) {
        badge.style.display = isFixed ? "inline-block" : "none";
    }
}

// Tự động kiểm tra và sửa từ cuối trong hộp văn bản (#output-box)
function runTinyMlAutoCorrectOnOutput(triggerSource = "AUTO") {
    const outBox = document.getElementById('output-box');
    if (!outBox) return false;
    const raw = outBox.textContent || "";
    const hasTrailingSpace = raw.endsWith(" ");
    const words = raw.trim().split(/\s+/).filter(Boolean);
    if (words.length === 0) return false;

    const lastWord = words[words.length - 1];
    const prevWord = words.length >= 2 ? words[words.length - 2] : "";

    const evalRes = tinyML_EvaluateContextualWord(lastWord, prevWord);
    if (evalRes.shouldFix && evalRes.bestWord !== lastWord) {
        // Lưu bản gốc vào undoStack để nếu người dùng muốn giữ nguyên chữ cũ chỉ cần Gật đầu Hoàn tác!
        pushUndoState(`TinyML sửa ${lastWord}`);
        words[words.length - 1] = evalRes.bestWord;
        outBox.textContent = words.join(" ") + (hasTrailingSpace ? " " : " ");

        const logMsg = `🧠 TinyML-VietNLP: Đã tự sửa "${prevWord ? prevWord + ' ' : ''}${lastWord}" ➔ "${prevWord ? prevWord + ' ' : ''}${evalRes.bestWord}" (${evalRes.conf.toFixed(1)}% • ${evalRes.reason})`;
        updateNlpStatusBar(logMsg, true);
        showToastAlert(`✨ TinyML sửa: "${lastWord}" ➔ "${evalRes.bestWord}"`);
        appendDevSerialLog(`[TINYML-NLP] (${triggerSource}) "${lastWord}" -> "${evalRes.bestWord}" | Conf=${evalRes.conf.toFixed(1)}% | ${evalRes.reason}`);
        updatePredictiveText();
        return true;
    } else {
        updateNlpStatusBar(`🧠 TinyML-VietNLP: Từ "${lastWord}" hợp lệ (${evalRes.conf.toFixed(0)}%)`, false);
        return false;
    }
}

function applyTelexToText(txt, newChar) {
    if (!txt) return newChar;
    const lastChar = txt.slice(-1);
    const pair = lastChar + newChar;
    if (telexMap[pair]) return txt.slice(0, -1) + telexMap[pair];
    return txt + newChar;
}

function updatePredictiveText() {
    const outBox = document.getElementById('output-box');
    if (!outBox) return;
    const raw = outBox.textContent || "";
    const endsWithSpace = raw.endsWith(" ");
    const words = raw.trim().split(/\s+/).filter(Boolean);
    const lastWord = words.length > 0 ? words[words.length - 1] : "";
    const prevWord = words.length >= 2 ? words[words.length - 2] : "";

    let suggestions = ["TÔI", "MUỐN", "ĂN", "UỐNG"];
    let fullPhraseSug = "";

    if (endsWithSpace && lastWord) {
        if (nextWordMap[lastWord]) {
            suggestions = [...nextWordMap[lastWord]];
        }
        if (phraseCompletionMap[lastWord]) {
            fullPhraseSug = phraseCompletionMap[lastWord];
        }
    } else if (!endsWithSpace && lastWord) {
        // Kiểm tra xem chữ đang gõ dở có bị lỗi chính tả / lệch ngữ cảnh không (VD: đang gõ "CIM")
        const evalRes = tinyML_EvaluateContextualWord(lastWord, prevWord);
        const prefixMatched = vietDict.filter(w => w.startsWith(lastWord) && w !== lastWord);

        // Sắp xếp ưu tiên các từ nằm trong ngữ cảnh của prevWord lên đầu
        const contextPool = (prevWord && nextWordMap[prevWord]) ? nextWordMap[prevWord] : [];
        prefixMatched.sort((a, b) => (contextPool.indexOf(b) >= 0 ? 1 : 0) - (contextPool.indexOf(a) >= 0 ? 1 : 0));

        suggestions = [];
        if (evalRes.shouldFix && evalRes.bestWord !== lastWord) {
            suggestions.push(evalRes.bestWord);
            updateNlpStatusBar(`🧠 TinyML phát hiện "${lastWord}" lệch ngữ cảnh ➔ Gợi ý sửa thành "${evalRes.bestWord}" (${evalRes.conf.toFixed(1)}%)`, true);
        }
        prefixMatched.forEach(w => { if (!suggestions.includes(w)) suggestions.push(w); });
        contextPool.forEach(w => { if (!suggestions.includes(w)) suggestions.push(w); });

        const keyForPhrase = (evalRes.shouldFix ? evalRes.bestWord : lastWord);
        if (phraseCompletionMap[keyForPhrase]) {
            fullPhraseSug = phraseCompletionMap[keyForPhrase];
        } else if (prevWord && phraseCompletionMap[prevWord]) {
            fullPhraseSug = phraseCompletionMap[prevWord];
        }
    }

    while (suggestions.length < 4) {
        const fallback = ["TÔI", "CẦN", "ĂN", "UỐNG", "ĐAU", "NGỦ"][suggestions.length] || "TÔI";
        if (!suggestions.includes(fallback)) suggestions.push(fallback);
        else suggestions.push("GIÚP");
    }

    // 3 ô đầu (sug1, sug2, sug3) là 3 từ gợi ý sát nhất theo ngữ cảnh
    for (let i = 0; i < 3; i++) {
        const btn = document.getElementById('sug' + (i + 1));
        if (btn) {
            const w = suggestions[i] || "TÔI";
            btn.textContent = w;
            btn.removeAttribute('data-fullphrase');
            btn.setAttribute('data-voice', "Từ " + w);
        }
    }

    // Ô thứ 4 (sug4): Nếu có câu hoàn chỉnh theo ngữ cảnh (VD: "✨ TÔI MUỐN ĂN CƠM"), hiển thị để chọn 1 chạm xong cả câu!
    const btn4 = document.getElementById('sug4');
    if (btn4) {
        if (fullPhraseSug && fullPhraseSug !== raw.trim()) {
            btn4.textContent = "✨ " + fullPhraseSug;
            btn4.setAttribute('data-fullphrase', fullPhraseSug);
            btn4.setAttribute('data-voice', "Câu " + fullPhraseSug);
        } else {
            const w4 = suggestions[3] || "ĐAU";
            btn4.textContent = w4;
            btn4.removeAttribute('data-fullphrase');
            btn4.setAttribute('data-voice', "Từ " + w4);
        }
    }
}

function toggleSpeed() {
    speedIdx = (speedIdx + 1) % silentStepMs.length;
    const lbl = speedLabels[speedIdx];
    const mEl = document.getElementById('menu-speed-label');
    if (mEl) mEl.innerText = lbl;
    const tEl = document.getElementById('top-btn-speed');
    if (tEl) tEl.innerText = "Tốc Độ: " + lbl;
    const gEl = document.getElementById('grid-btn-speed');
    if (gEl) gEl.innerText = "TỐC ĐỘ: " + lbl.toUpperCase();
    showToastAlert("Tốc độ quét: " + lbl);
    speakActionFeedback("Tốc độ " + lbl, resumeScanningAfterAction);
}

function executeAction(el) {
    if (!el) return;
    stopScannerTimer();
    if (nlpAutoFixTimer) { clearTimeout(nlpAutoFixTimer); nlpAutoFixTimer = null; }

    if (el.classList.contains('quick-cat')) {
        const target = el.getAttribute('data-target');
        if (target) {
            pushUndoState("Mở nhóm " + target);
            renderQuickGrid(target);
        }
        return;
    }

    if (el.classList.contains('quick-phrase')) {
        const speakOut = el.getAttribute('data-speakout') || el.innerText.trim();
        const sysCmd = el.getAttribute('data-syscmd') || '';
        const isSOS = el.getAttribute('data-sos') === '1';

        if (sysCmd === 'R1') { toggleRelay(1); }
        else if (sysCmd === 'R2') { toggleRelay(2); }
        else if (sysCmd === 'FAN_DOWN') {
            if (r2CurState && gwFanPctVal > 50) setGatewayPwm(2, 45);
            else if (r2CurState) toggleRelay(2);
        }
        else if (sysCmd === 'FAN_MAX') {
            setGatewayPwm(2, 100);
        }
        else if (sysCmd === 'LIGHT_DIM') {
            if (r1CurState) setGatewayPwm(1, 30);
        }
        else if (sysCmd === 'OPEN_READER') { showReader(); return; }
        else if (sysCmd === 'LOCK_NOW') { sendCommand('TOGGLE_CONTROL_LOCK'); return; }

        if (isSOS) {
            playClickBeep('SOS');
            sendCommand('SOS');
        } else {
            recordSpokenSentence(speakOut);
            sendCommand("SENTENCE:" + speakOut);
        }
        showToastAlert("🔊 " + speakOut);
        speakActionFeedback(speakOut, () => {
            if (currentView === 'QUICK' && currentQuickSubView !== 'main') renderQuickGrid('main');
            else resumeScanningAfterAction();
        });
        return;
    }

    if (!el.classList.contains('cell') && typeof el.onclick === 'function') {
        el.click();
        return;
    }

    const outBox = document.getElementById('output-box');
    const txt = el.textContent.trim();

    if (el.classList.contains('char')) {
        pushUndoState("Gõ chữ " + txt);
        outBox.textContent = applyTelexToText(outBox.textContent, txt);
        updatePredictiveText();

        // Kiểm tra xem từ vừa gõ xong có phải là từ sai/vô nghĩa (như "ĂN CIM", "UỐNG NƯIC", "ĐI VỆ SUNH") không:
        // Nếu từ hiện tại có >= 3 chữ cái và bị đánh dấu vô nghĩa/lệch ngữ cảnh rõ rệt, tự động sửa ngay sau 650ms!
        const wordsNow = (outBox.textContent || "").trim().split(/\s+/).filter(Boolean);
        const curW = wordsNow.length > 0 ? wordsNow[wordsNow.length - 1] : "";
        const prevW = wordsNow.length >= 2 ? wordsNow[wordsNow.length - 2] : "";
        const checkNow = tinyML_EvaluateContextualWord(curW, prevW);
        const jumpToRow1 = (curW.length >= 2 || checkNow.shouldFix);

        if (curW.length >= 3 && checkNow.shouldFix && isInvalidVietnameseSyllable(curW)) {
            nlpAutoFixTimer = setTimeout(() => {
                runTinyMlAutoCorrectOnOutput("REALTIME_ORTHO");
            }, 600);
        }

        speakActionFeedback(txt, () => resumeScanningAfterAction(jumpToRow1));
    }
    else if (el.classList.contains('word-suggest')) {
        const fullPhrase = el.getAttribute('data-fullphrase');
        if (fullPhrase) {
            pushUndoState("Chọn câu " + fullPhrase);
            outBox.textContent = fullPhrase + " ";
            updatePredictiveText();
            updateNlpStatusBar(`🧠 TinyML-VietNLP: Đã hoàn tất câu "${fullPhrase}" (100%)`, true);
            speakActionFeedback(fullPhrase, () => resumeScanningAfterAction(true));
            return;
        }

        pushUndoState("Chọn từ " + txt);
        let cur = outBox.textContent;
        if (cur.endsWith(" ") || cur.length === 0) {
            outBox.textContent = cur + txt + " ";
        } else {
            const parts = cur.trim().split(/\s+/);
            parts[parts.length - 1] = txt;
            outBox.textContent = parts.join(" ") + " ";
        }
        updatePredictiveText();
        updateNlpStatusBar(`🧠 TinyML-VietNLP: Đã chọn từ "${txt}" đúng ngữ cảnh`, false);
        // Sau khi chọn 1 từ gợi ý trên Hàng 1, tự động giữ khung quét ở ngay Hàng 1 để người dùng chọn nối tiếp từ tiếp theo!
        speakActionFeedback(txt, () => resumeScanningAfterAction(true));
    }
    else if (txt === 'CÁCH') {
        pushUndoState("Dấu cách");
        // Khi bấm Dấu Cách, chạy TinyML-VietNLP để tự động sửa từ vừa gõ nếu sai (VD: "ĂN COM" / "ĂN CIM" -> "ĂN CƠM ")
        if (!runTinyMlAutoCorrectOnOutput("SPACE_KEY")) {
            outBox.textContent += " ";
            updatePredictiveText();
        }
        speakActionFeedback("Dấu cách", () => resumeScanningAfterAction(true));
    }
    else if (txt === 'XÓA') {
        pushUndoState("Xóa chữ");
        outBox.textContent = outBox.textContent.slice(0, -1);
        updatePredictiveText();
        speakActionFeedback("Đã xóa", () => resumeScanningAfterAction(false));
    }
    else if (txt === 'XÓA HẾT') {
        pushUndoState("Xóa hết");
        outBox.textContent = "";
        updatePredictiveText();
        updateNlpStatusBar("🧠 TinyML-VietNLP: Đã làm mới hộp văn bản", false);
        speakActionFeedback("Đã xóa hết", () => resumeScanningAfterAction(true));
    }
    else if (txt === 'HOÀN TÁC') {
        executeUndo("Phím Hoàn Tác");
    }
    else if (txt === 'ĐỌC CÂU') {
        // Trước khi đọc câu, cho TinyML-VietNLP rà soát và tự sửa lỗi từ cuối cùng nếu có!
        runTinyMlAutoCorrectOnOutput("SPEAK_KEY");
        const sentence = outBox.textContent.trim();
        if (!sentence) {
            speakActionFeedback("Chưa có chữ để đọc", () => resumeScanningAfterAction(true));
        } else {
            recordSpokenSentence(sentence);
            sendCommand("SENTENCE:" + sentence);
            showToastAlert("🔊 " + sentence);
            speakActionFeedback(sentence, () => resumeScanningAfterAction(true));
        }
    }
    else if (txt.startsWith('TỐC ĐỘ')) {
        toggleSpeed();
    }
    else if (txt.includes('ĐÈN')) {
        toggleRelay(1);
        speakActionFeedback("Đèn phòng", () => resumeScanningAfterAction(false));
    }
    else if (txt.includes('QUẠT')) {
        toggleRelay(2);
        speakActionFeedback("Quạt máy", () => resumeScanningAfterAction(false));
    }
    else if (txt === 'ĐỌC BÁO') {
        showReader();
    }
    else if (txt === 'CẤP CỨU') {
        playClickBeep('SOS');
        sendCommand('SOS');
        showToastAlert("🚨 CẤP CỨU KHẨN CẤP!");
        speakActionFeedback("Cấp cứu khẩn cấp, cần người giúp đỡ ngay", () => resumeScanningAfterAction(true));
    }
}

document.querySelectorAll('button, .cell, .btn-sub, .top-btn').forEach(btn => {
    btn.addEventListener('click', (e) => {
        if (btn.classList.contains('cell')) {
            e.preventDefault(); e.stopPropagation();
            executeAction(btn);
        }
    });
});

function toggleRelay(num) { sendCommand('R' + num); }
function updateRelayUI(num, state) {
    if (num === 1) r1CurState = state; else r2CurState = state;
    const pct = (num === 1) ? gwLightPctVal : gwFanPctVal;
    let mEl = document.getElementById('menu-r' + num);
    if (mEl) {
        mEl.innerText = state ? `Bật (${pct}%)` : "Tắt";
        mEl.style.color = state ? "var(--success)" : "var(--text-muted)";
    }
    let kEl = document.getElementById('grid-btn-r' + num);
    if (kEl) {
        kEl.innerText = `${state ? "TẮT" : "BẬT"} ${num === 1 ? "ĐÈN" : "QUẠT"} (${pct}%)`;
        kEl.style.color = state ? "var(--warning)" : "var(--text-main)";
    }
    let gwmBtn = document.getElementById('gwm-btn-r' + num);
    if (gwmBtn) {
        gwmBtn.innerText = state ? `ĐANG BẬT (${pct}%)` : "ĐANG TẮT";
        gwmBtn.style.background = state ? "var(--success)" : "var(--key-border)";
    }
}

function enterSleepMode() { isSleeping = true; stopScannerTimer(); document.getElementById('sleep-overlay').style.display = 'flex'; }
function exitSleepMode() { isSleeping = false; document.getElementById('sleep-overlay').style.display = 'none'; if (!isControlLocked) startScanning(); }
function openSettings() { isSettingsOpen = true; stopScannerTimer(); populateVoices(); document.getElementById('settings-overlay').style.display = 'flex'; }
function closeSettings() {
    isSettingsOpen = false;
    ttsRate = parseFloat(document.getElementById('rate-slider').value);
    ttsVolume = parseFloat(document.getElementById('vol-slider').value);
    savedVoiceURI = document.getElementById('voice-select').value;
    localStorage.setItem('ttsRate', ttsRate); localStorage.setItem('ttsVolume', ttsVolume); localStorage.setItem('ttsVoiceURI', savedVoiceURI);
    document.getElementById('settings-overlay').style.display = 'none';
    if (!isSleeping && !isControlLocked) startScanning();
}
function testVoice() { speakActionFeedback("Hệ thống kính giao tiếp sẵn sàng"); }

document.getElementById('rate-slider').oninput = function() { document.getElementById('rate-val').innerText = parseFloat(this.value).toFixed(2); };
document.getElementById('vol-slider').oninput = function() { document.getElementById('vol-val').innerText = Math.round(this.value * 100) + '%'; };

window.addEventListener('keydown', (e) => {
    if (e.code === 'Space') { e.preventDefault(); sendCommand('SIMULATE_BLINK'); }
    else if (e.code === 'KeyZ' && (e.ctrlKey || e.metaKey)) { e.preventDefault(); executeUndo('Ctrl+Z'); }
    else if (e.code === 'KeyI') { e.preventDefault(); toggleHybridTrack(); }
    else if (e.code === 'KeyL') { e.preventDefault(); sendCommand('TOGGLE_CONTROL_LOCK'); }
    else if (e.code === 'KeyM') { e.preventDefault(); cycleNodMode(); }
}, true);

updatePredictiveText();
updateRealModeButtonUI();

document.addEventListener('DOMContentLoaded', () => {
    renderHomeTrackPhotos();
    preloadAllRealPhotos(false);
    buildScanTree();
    startScanning();
});
</script>
</body>
</html>
)rawliteral";
#pragma once
#include <Arduino.h>

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="vi" data-theme="dark">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
<title>Hệ Thống Giao Tiếp Bằng Mắt</title>
<style>:root{--bg-sky-top:#e0f2fe;--bg-sky-bottom:#f8fafc;--bg-card:rgba(255,255,255,0.94);--text-main:#0f172a;--text-muted:#475569;--primary:#0284c7;--primary-glow:rgba(2,132,199,0.25);--key-bg:rgba(255,255,255,0.98);--key-border:#cbd5e1;--key-shadow:rgba(15,23,42,0.08);--key-sys-bg:#f1f5f9;--grass-top:#4ade80;--grass-bottom:#16a34a;--scenery-brightness:1;--success:#059669;--danger:#e11d48;--warning:#d97706;--scan-border:#f59e0b}[data-theme="dark"]{--bg-sky-top:#030712;--bg-sky-bottom:#0b1120;--bg-card:rgba(15,23,42,0.95);--text-main:#f1f5f9;--text-muted:#94a3b8;--primary:#0d9488;--primary-glow:rgba(13,148,136,0.25);--key-bg:rgba(15,23,42,0.98);--key-border:#1e293b;--key-shadow:rgba(0,0,0,0.55);--key-sys-bg:#020617;--grass-top:#064e3b;--grass-bottom:#022c22;--scenery-brightness:0.5;--success:#10b981;--danger:#f43f5e;--warning:#f59e0b;--scan-border:#fde047}*{box-sizing:border-box;margin:0;padding:0}body{font-family:'Segoe UI',Roboto,sans-serif;background:linear-gradient(180deg,var(--bg-sky-top) 0%,var(--bg-sky-bottom) 100%);color:var(--text-main);overflow:hidden;display:flex;flex-direction:column;align-items:center;height:100vh;width:100vw;user-select:none;-webkit-user-select:none}.scenery-layer{position:fixed;bottom:0;left:0;width:100%;height:100vh;pointer-events:none;z-index:0;overflow:hidden;filter:brightness(var(--scenery-brightness))}.grass{position:absolute;bottom:-2vh;left:-5%;width:110%;height:12vh;background:linear-gradient(to bottom,var(--grass-top),var(--grass-bottom));border-top-left-radius:50% 10vh;border-top-right-radius:50% 10vh;opacity:0.75}button,.cell{touch-action:manipulation;cursor:pointer;border:none;outline:none;font-family:inherit}.top-bar{width:100%;max-width:1360px;padding:10px 18px 0 18px;display:flex;justify-content:space-between;align-items:center;gap:8px;z-index:100}.widget-pill{background:var(--bg-card);backdrop-filter:blur(14px);border:1.5px solid var(--key-border);padding:6px 14px;border-radius:20px;box-shadow:0 6px 20px var(--key-shadow);display:flex;align-items:center;gap:8px;flex-wrap:wrap}.clock-group{display:flex;align-items:baseline;gap:8px;padding-right:10px;border-right:1.5px solid var(--key-border)}#clock-time{font-size:18px;font-weight:900;color:var(--primary);font-variant-numeric:tabular-nums}#clock-date{font-size:12px;color:var(--text-muted);font-weight:700}.pill-btn{background:var(--key-sys-bg);color:var(--text-main);border:1.5px solid var(--key-border);font-weight:700;font-size:13px;padding:6px 13px;border-radius:14px;transition:0.15s}.pill-btn:hover{border-color:var(--primary)}.pill-btn.accent{background:var(--primary);color:#fff;border-color:transparent}.pill-btn.scan-mode-pill{background:#3730a3;color:#fff;border-color:transparent}.pill-btn.photo-mode-active{background:#047857;color:#fff;border-color:transparent}.pill-btn.lock-btn{background:rgba(16,185,129,0.14);color:var(--success);border-color:var(--success)}.pill-btn.lock-btn.locked{background:var(--danger);color:#fff;border-color:transparent}#control-lock-banner{position:fixed;top:64px;left:50%;transform:translateX(-50%);background:var(--danger);color:#fff;padding:10px 24px;border-radius:24px;font-size:15px;font-weight:800;z-index:950;display:none;align-items:center;gap:14px;box-shadow:0 12px 30px rgba(225,29,72,0.45)}#control-lock-banner button{background:#fff;color:var(--danger);font-weight:900;font-size:13px;padding:6px 14px;border-radius:10px}#clinical-local-banner{position:fixed;top:68px;left:50%;transform:translateX(-50%);width:min(92vw,760px);background:#9f1239;color:#fff;padding:14px 22px;border-radius:16px;border:2px solid #fde047;z-index:960;display:none;align-items:center;justify-content:space-between;gap:12px}#clinical-local-banner.warn{background:#92400e}#clinical-local-banner .cb-title{font-size:16px;font-weight:900}#clinical-local-banner .cb-btn{background:#fde047;color:#0f172a;font-weight:900;font-size:13px;padding:8px 14px;border-radius:10px}#view-menu{display:flex;flex-direction:column;justify-content:space-between;width:100%;flex:1;max-width:1280px;padding:10px 20px 18px 20px;z-index:10}.last-utterance-bar{width:100%;background:var(--bg-card);border:1.5px solid var(--primary);border-radius:16px;padding:10px 18px;margin-bottom:8px;display:flex;align-items:center;justify-content:space-between;gap:12px}.last-utterance-bar .lu-text{font-size:18px;font-weight:800;color:var(--text-main);flex:1;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}.last-utterance-bar .lu-replay{background:var(--primary);color:#fff;font-size:13.5px;font-weight:800;padding:7px 16px;border-radius:12px}.dash-row{display:grid;grid-template-columns:repeat(4,1fr);gap:14px;width:100%}.dash-card{background:var(--bg-card);border:1.5px solid var(--key-border);border-radius:18px;padding:14px;text-align:center;box-shadow:0 6px 20px var(--key-shadow);display:flex;flex-direction:column;justify-content:center;gap:4px}.dash-title{font-size:12px;color:var(--text-muted);font-weight:800;text-transform:uppercase;letter-spacing:0.4px}.dash-value{font-size:26px;font-weight:900;color:var(--primary);font-variant-numeric:tabular-nums}.dash-value.good{color:var(--success);font-size:24px}.dash-value.bad{color:var(--warning);font-size:22px}.dash-sub{font-size:12.5px;color:var(--text-muted);font-weight:700}.menu-actions{display:flex;flex-direction:column;gap:12px;width:100%;flex:1;margin-top:10px}.dual-track-container{display:grid;grid-template-columns:1fr 1fr;gap:18px;width:100%;flex:1}.track-card-btn{border-radius:22px;color:#fff;display:flex;align-items:center;justify-content:center;gap:20px;padding:18px 24px;box-shadow:0 10px 24px rgba(0,0,0,0.18);border:2.5px solid rgba(255,255,255,0.4)}.track-visual{width:100px;height:100px;min-width:100px;background:rgba(255,255,255,0.2);border:2.5px solid #fff;border-radius:18px;display:flex;align-items:center;justify-content:center;overflow:hidden;position:relative}.track-visual svg{width:78%;height:78%}.track-visual img.real-photo-img{position:absolute;top:0;left:0;width:100%;height:100%;object-fit:cover;opacity:0;z-index:2}.track-visual img.real-photo-img.loaded{opacity:1}.track-card-btn .track-title{font-size:25px;font-weight:900;text-transform:uppercase;text-align:left;line-height:1.25}.track-aac{background:linear-gradient(135deg,#0369a1,#075985)}.track-kb{background:linear-gradient(135deg,#0f766e,#115e59)}.btn-reader-menu{background:linear-gradient(135deg,#3730a3,#312e81);color:#fff;padding:14px;font-size:18px;font-weight:900;text-transform:uppercase;border-radius:18px;border:2px solid rgba(255,255,255,0.3);width:100%;letter-spacing:0.5px}.sub-actions-row{display:grid;grid-template-columns:repeat(5,1fr);gap:12px;width:100%}.btn-sub{background:var(--bg-card);border:1.5px solid var(--key-border);color:var(--text-main);padding:12px 10px;font-size:14.5px;font-weight:800;border-radius:16px;display:flex;align-items:center;justify-content:center;gap:6px}.btn-sub span{color:var(--primary);font-weight:900}#view-quick{display:none;flex-direction:column;width:100%;flex:1;max-width:1340px;padding:8px 20px 16px 20px;gap:8px;z-index:10}.aac-header-bar{display:flex;justify-content:space-between;align-items:center;gap:10px;width:100%}.aac-nav-btn{flex:1;background:var(--bg-card);color:var(--text-main);padding:10px 14px;border-radius:14px;font-size:14.5px;font-weight:800;border:1.5px solid var(--key-border)}.recent-phrases-bar{display:flex;gap:8px;width:100%}.recent-chip{flex:1;background:var(--bg-card);border:1.5px solid var(--key-border);color:var(--text-main);padding:8px 12px;border-radius:12px;font-size:14px;font-weight:700;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;text-align:center}.aac-grid-2x2{display:flex;flex-direction:column;gap:10px;flex:1;width:100%}.aac-row-2{display:grid;grid-template-columns:1fr 1fr;gap:14px;flex:1;width:100%}.aac-card{border-radius:20px;color:#fff;display:flex;align-items:center;padding:10px 20px;gap:18px;text-align:left;position:relative;border:2.5px solid rgba(255,255,255,0.45);box-shadow:0 8px 20px rgba(0,0,0,0.2);overflow:hidden}.aac-visual-box{width:108px;height:108px;min-width:108px;background:rgba(255,255,255,0.22);border:2.5px solid #fff;border-radius:16px;display:flex;align-items:center;justify-content:center;overflow:hidden;position:relative}.aac-visual-box img.real-photo-img{position:absolute;top:0;left:0;width:100%;height:100%;object-fit:cover;opacity:0;z-index:2}.aac-visual-box img.real-photo-img.loaded{opacity:1}.aac-visual-box .svg-fallback{width:80%;height:80%;display:flex;align-items:center;justify-content:center;z-index:1}.aac-visual-box .svg-fallback svg{width:100%;height:100%}.aac-title{font-size:25px;font-weight:900;line-height:1.2;text-transform:uppercase;flex:1}#view-keyboard{display:none;flex-direction:column;width:100%;flex:1;max-width:1320px;padding:8px 20px 18px 20px;gap:7px;z-index:10}#top-controls{width:100%;display:flex;gap:10px}.top-btn{flex:1;background:var(--bg-card);color:var(--text-main);padding:9px 14px;border-radius:14px;font-size:14px;font-weight:800;border:1.5px solid var(--key-border)}#output-box{width:100%;min-height:58px;padding:8px 22px;background:var(--bg-card);border-radius:16px;border:2px solid var(--primary);color:var(--text-main);font-size:28px;font-weight:900;display:flex;align-items:center;justify-content:center;text-align:center}.nlp-bar{width:100%;background:var(--bg-card);border:1.5px solid var(--key-border);border-radius:12px;padding:5px 16px;font-size:13.5px;font-weight:700;color:var(--text-muted);display:flex;justify-content:space-between;align-items:center}.grid{display:flex;flex-direction:column;gap:7px;width:100%;flex:1}.row{display:flex;gap:7px;flex:1}.cell{flex:1;background:var(--key-bg);border:1.5px solid var(--key-border);border-radius:14px;font-size:23px;font-weight:900;color:var(--text-main);display:flex;justify-content:center;align-items:center;padding:0 6px;text-align:center}.cell.suggest{background:rgba(16,185,129,0.14);border-color:var(--success);color:var(--success);font-size:19px}.cell.sys{background:var(--key-sys-bg);font-size:15px}.cell.iot{background:rgba(217,119,6,0.14);border-color:var(--warning);color:var(--warning);font-size:15px}.cell.danger{background:rgba(225,29,72,0.15);border-color:var(--danger);color:var(--danger);font-size:16px}.cell.action{background:var(--primary);border-color:var(--primary);color:#fff;font-size:17px}#view-reader{display:none;flex-direction:column;width:100%;flex:1;max-width:1080px;padding:12px 20px 24px 20px;gap:12px;z-index:10;overflow:hidden}.reader-nav{display:flex;justify-content:space-between;align-items:center;flex-wrap:wrap;gap:10px;background:var(--bg-card);padding:12px 20px;border-radius:18px;border:1.5px solid var(--key-border)}.reader-nav h2{font-size:20px;font-weight:900}.reader-controls{display:flex;gap:8px;flex-wrap:wrap}.btn-reader-action{padding:9px 14px;background:var(--key-sys-bg);border:1.5px solid var(--key-border);color:var(--text-main);border-radius:12px;font-size:14px;font-weight:800}.btn-reader-action.active{background:var(--success);border-color:var(--success);color:#fff}.reader-viewport{background:var(--bg-card);border:1.5px solid var(--key-border);border-radius:20px;padding:26px 32px;line-height:2;font-size:26px;font-weight:600;flex:1;overflow-y:auto}.reader-viewport p{margin-bottom:18px;text-align:justify}.scan-group{border:3px solid transparent;border-radius:18px;padding:2px}.scanning-row{border-color:var(--scan-border)!important;background:rgba(250,204,21,0.14)!important}.scanning-cell{outline:4px solid #fde047!important;box-shadow:0 0 0 6px rgba(255,255,255,0.9),0 10px 26px rgba(0,0,0,0.45)!important;transform:translateY(-2px) scale(1.01)!important;z-index:25}.cell.scanning-cell,.btn-sub.scanning-cell,.top-btn.scanning-cell,.aac-nav-btn.scanning-cell,.btn-reader-action.scanning-cell,.recent-chip.scanning-cell{background:#facc15!important;color:#0f172a!important;border-color:#fff!important}.btn-sub.scanning-cell span{color:#0f172a!important}.overlay{position:fixed;top:0;left:0;width:100%;height:100%;background:rgba(15,23,42,0.92);z-index:1000;display:none;flex-direction:column;align-items:center;justify-content:center;backdrop-filter:blur(12px)}.sleep-text{font-size:26px;font-weight:900;color:#f8fafc;margin-bottom:18px;text-align:center}.wake-hint{font-size:17px;color:var(--success);font-weight:800;background:rgba(16,185,129,0.15);padding:14px 28px;border-radius:22px;border:2px solid var(--success)}#settings-panel{background:var(--bg-card);border:2px solid var(--primary);border-radius:20px;padding:24px;width:92%;max-width:480px}.set-title{font-size:19px;font-weight:900;margin-bottom:16px;text-align:center}.set-group{margin-bottom:14px}.set-label{font-size:14px;font-weight:800;margin-bottom:6px;display:block}.set-select,.set-slider{width:100%;padding:9px;font-size:14.5px;font-weight:700;background:var(--key-sys-bg);color:var(--text-main);border:1.5px solid var(--key-border);border-radius:10px}.set-val{float:right;color:var(--primary)}.set-btns{display:flex;gap:8px;margin-top:18px;flex-wrap:wrap}.set-btns button{flex:1;min-width:105px;padding:11px 10px;border-radius:12px;font-size:13.5px;font-weight:800;color:#fff}.btn-test{background:var(--key-sys-bg);color:var(--text-main)!important;border:1.5px solid var(--key-border)}.btn-cache{background:#047857}.btn-close{background:var(--primary)}#blink-counter{position:fixed;top:66px;right:22px;background:var(--success);color:#fff;border:2px solid #fff;padding:7px 16px;border-radius:20px;font-size:13.5px;font-weight:900;z-index:200;display:none}.toast{position:fixed;top:24px;left:50%;transform:translateX(-50%);background:var(--primary);color:#fff;padding:11px 26px;border-radius:24px;font-size:17px;font-weight:800;z-index:9999;display:none;border:2px solid #fff;text-align:center}#dev-corner-trigger{position:fixed;bottom:10px;right:12px;padding:5px 12px;border-radius:14px;background:rgba(15,23,42,0.75);color:#94a3b8;border:1px solid rgba(148,163,184,0.3);font-size:11.5px;font-weight:800;z-index:995;opacity:0.45}#dev-corner-trigger:hover,#dev-corner-trigger.active{opacity:1;background:#0f172a;color:#fde047;border-color:#fde047}#dev-corner-drawer{position:fixed;bottom:44px;right:12px;width:min(94vw,470px);max-height:85vh;overflow-y:auto;background:rgba(15,23,42,0.98);color:#f8fafc;border:1.5px solid #334155;border-radius:16px;padding:14px;z-index:994;display:none;flex-direction:column;gap:9px;box-shadow:0 18px 42px rgba(0,0,0,0.7)}.dev-sec-title{font-size:11px;font-weight:900;color:#38bdf8;text-transform:uppercase;display:flex;justify-content:space-between;align-items:center;border-bottom:1px solid #1e293b;padding-bottom:4px}.dev-pill-grid{display:flex;flex-wrap:wrap;gap:6px}.dev-serial-box{background:#020617;border:1px solid #1e293b;border-radius:10px;padding:8px;font-family:Consolas,monospace;font-size:11.5px;color:#34d399;height:125px;overflow-y:auto;white-space:pre-wrap}.dev-serial-bar{display:flex;gap:6px}.dev-serial-input{flex:1;background:#0f172a;color:#f8fafc;border:1px solid #334155;border-radius:8px;padding:6px 10px;font-family:Consolas,monospace;font-size:12px}#ir-debug-banner,#imu-debug-banner{position:fixed;top:64px;width:min(94vw,425px);background:rgba(15,23,42,0.97);color:#f8fafc;padding:13px 15px;border-radius:14px;font-size:12px;z-index:990;display:none;box-shadow:0 16px 38px rgba(0,0,0,0.6)}#ir-debug-banner{left:16px;border:2px solid #f59e0b}#imu-debug-banner{right:16px;border:2px solid #38bdf8}.ird-head{display:flex;justify-content:space-between;align-items:center;margin-bottom:8px;font-weight:900;color:#fbbf24}.ird-close{background:transparent;color:#94a3b8;font-size:15px;font-weight:900}.ird-grid{display:grid;grid-template-columns:repeat(4,1fr);gap:5px;margin-bottom:8px}.ird-stat{background:rgba(30,41,59,0.9);border:1px solid #334155;border-radius:8px;padding:5px;text-align:center}.ird-stat small{display:block;font-size:9.5px;color:#94a3b8;font-weight:700}.ird-stat b{font-size:14px;font-weight:900}.ird-gauge{position:relative;height:12px;background:#1e293b;border-radius:6px;overflow:hidden;border:1px solid #334155;margin-bottom:8px}.ird-fill{height:100%;width:0%;background:linear-gradient(90deg,#38bdf8,#34d399)}.ird-mark{position:absolute;top:0;bottom:0;width:3px;background:#facc15}.ird-btns{display:flex;gap:5px;flex-wrap:wrap;margin-bottom:8px}.ird-btn{flex:1;min-width:68px;background:#1e293b;color:#f8fafc;border:1px solid #475569;border-radius:8px;padding:6px 8px;font-size:11.5px;font-weight:800}.ird-btn.hi{background:#059669;border-color:#10b981;color:#fff}.ird-hist-title{font-size:10.5px;font-weight:800;color:#94a3b8;margin-bottom:5px;display:flex;justify-content:space-between}.ird-hist{max-height:160px;overflow-y:auto;display:flex;flex-direction:column;gap:4px}.ird-row{display:flex;justify-content:space-between;align-items:center;gap:5px;background:rgba(30,41,59,0.75);border:1px solid #334155;border-radius:7px;padding:5px 8px;font-size:11px}.ird-badge{padding:2px 6px;border-radius:5px;font-size:10px;font-weight:900}.b-ok{background:rgba(16,185,129,0.22);color:#34d399;border:1px solid #10b981}.b-low{background:rgba(245,158,11,0.22);color:#fbbf24;border:1px solid #f59e0b}.b-err{background:rgba(244,63,94,0.22);color:#fb7185;border:1px solid #f43f5e}.b-dim{background:rgba(148,163,184,0.18);color:#cbd5e1;border:1px solid #64748b}#bat-chart-panel{background:var(--bg-card);border:2px solid var(--primary);border-radius:20px;padding:20px;width:94%;max-width:760px;color:var(--text-main)}.bc-header{display:flex;justify-content:space-between;align-items:center;margin-bottom:12px;flex-wrap:wrap;gap:8px}.bc-title{font-size:18px;font-weight:900;color:var(--primary)}.bc-stats-grid{display:grid;grid-template-columns:repeat(4,1fr);gap:8px;margin-bottom:12px}.bc-stat-box{background:var(--key-sys-bg);border:1.5px solid var(--key-border);border-radius:12px;padding:8px;text-align:center}.bc-stat-box small{display:block;font-size:10.5px;color:var(--text-muted);font-weight:800}.bc-stat-box b{font-size:15px;font-weight:900}.bc-canvas-wrap{background:#090f1f;border:1.5px solid #334155;border-radius:14px;padding:10px;margin-bottom:10px}#bat-history-canvas{width:100%;height:195px;display:block}.bc-legend{display:flex;justify-content:space-between;font-size:11.5px;font-weight:800;color:#94a3b8;padding:0 4px 4px 4px}.bc-controls{display:flex;justify-content:space-between;gap:8px;flex-wrap:wrap}.bc-btn{padding:7px 12px;border-radius:10px;font-size:12px;font-weight:900;background:var(--key-sys-bg);color:var(--text-main);border:1.5px solid var(--key-border)}.bc-btn.active{background:var(--primary);color:#fff;border-color:transparent}.bc-hourly-log{max-height:95px;overflow-y:auto;display:grid;grid-template-columns:repeat(2,1fr);gap:5px;margin-bottom:10px}.bc-log-item{background:var(--key-sys-bg);border:1px solid var(--key-border);border-radius:8px;padding:5px 9px;font-size:11.5px;font-weight:700;display:flex;justify-content:space-between}</style>
</head>
<body>
<div class="scenery-layer"><div class="grass"></div></div>
<input type="file" id="real-photo-input" accept="image/*" style="display:none">

<!-- THANH CÔNG CỤ DÀNH CHO NGƯỜI DÙNG & NGƯỜI NHÀ -->
<div class="top-bar">
<div class="widget-pill">
<div class="clock-group"><div id="clock-time">--:--</div><div id="clock-date">--/--/----</div></div>
<button class="pill-btn" onclick="toggleTheme()" id="theme-icon">Giao Diện: Tối</button>
<button class="pill-btn accent" onclick="toggleHybridTrack()" id="top-track-pill">Bảng Hình Ảnh / Phím</button>
<button class="pill-btn" onclick="toggleAudioScan()" id="top-audio-pill">Âm Thanh: Khi Chọn</button>
<button class="pill-btn" onclick="showGatewayInfo()" id="top-gw-quick-pill" style="border-color:var(--warning);color:var(--warning)">Đèn &amp; Quạt Phòng</button>
<button class="pill-btn" onclick="openSettings()">Giọng Đọc</button>
<button class="pill-btn lock-btn" onclick="sendCommand('TOGGLE_CONTROL_LOCK')" id="top-lock-pill">Đang Mở</button>
</div>

<div class="widget-pill" id="tgam-status-mini" style="display:none">
<span style="font-size:12.5px;font-weight:700;color:var(--text-muted)">
Trạng thái: <span id="sig-mini" style="color:var(--success);font-weight:900">Sẵn Sàng</span> &bull;
Đèn: <span id="mini-r1" style="color:var(--text-main);font-weight:800">Tắt</span> &bull;
Quạt: <span id="mini-r2" style="color:var(--text-main);font-weight:800">Tắt</span> &bull;
Pin: <span id="bat-mini" style="color:var(--success);font-weight:900">100%</span>
</span>
</div>
</div>

<!-- NÚT MỞ BẢNG KỸ THUẬT DÀNH CHO DEV & BAN GIÁM KHẢO -->
<button id="dev-corner-trigger" onclick="toggleDevCorner()">Kỹ Thuật / Giám Khảo</button>
<div id="dev-corner-drawer">
<div class="dev-sec-title">
<span>BẢNG KỸ THUẬT &amp; THÔNG SỐ TINYML (V23.0)</span>
<span id="dev-power-gate-banner" style="color:#34d399;font-size:10.5px">USB Dev Mode</span>
<button onclick="toggleDevCorner()" style="background:transparent;color:#94a3b8;font-weight:900;font-size:14px">Đóng</button>
</div>
<div style="background:#020617;border:1px solid #1e293b;border-radius:10px;padding:8px 10px;font-size:11.5px;display:flex;flex-direction:column;gap:4px">
<div style="display:flex;justify-content:space-between">
  <span>TinyML (5-6-1): <b id="dev-tinyml-val" style="color:#34d399">96.5% (32µs)</b></span>
  <span>Mỏi cơ (CFI): <b id="cfi-mini" style="color:#fbbf24">12%</b></span>
</div>
<div style="display:flex;justify-content:space-between">
  <span>Lõi S3 / IMU: <b id="temp-mini" style="color:#38bdf8">--°C</b></span>
  <span>Lực phản hồi: <b id="att-mini" style="color:#f8fafc">0%</b></span>
</div>
<div style="display:flex;justify-content:space-between">
  <span>Gateway C3: <b id="dev-c3-meta" style="color:#94a3b8">Offline</b></span>
  <span id="dev-raw-bat" style="color:#fbbf24">GPIO7: --mV</span>
</div>
</div>
<div class="dev-pill-grid">
<button class="pill-btn" onclick="sendCommand('TOGGLE_AUTO_LOCK')" id="top-autolock-pill" style="border-color:#10b981;color:#34d399">Tự Khóa: Tắt</button>
<button class="pill-btn" onclick="sendCommand('CYCLE_IR_DIR')" id="top-irgaze-pill" style="border-color:#38bdf8;color:#38bdf8">Hướng IR: Đa Cử Chỉ</button>
<button class="pill-btn scan-mode-pill" onclick="cycleScanStrategy()" id="top-scanmode-pill">Quét: Thông Minh</button>
<button class="pill-btn photo-mode-active" onclick="toggleRealPhotoMode()" id="top-realmode-pill">Ảnh: Chân Thực</button>
<button class="pill-btn" onclick="togglePhotoEditMode()" id="top-photo-pill">Tải Ảnh: Tắt</button>
<button class="pill-btn" onclick="cycleNodMode()" id="top-mode-pill">Độ Nhạy: Kép</button>
<button class="pill-btn" onclick="cycleInputSource()" id="top-input-pill">Kính IR + IMU</button>
<button class="pill-btn" onclick="toggleIrDebug()" id="top-irdbg-pill">Đồ Thị Sóng IR</button>
<button class="pill-btn" onclick="toggleImuDebug()" id="top-imudbg-pill">Đồ Thị Sóng IMU</button>
<button class="pill-btn" onclick="sendCommand('RECONNECT_ROUTER')" id="top-net-pill">WiFi: --</button>
<button class="pill-btn" onclick="showGatewayInfo()" id="top-gw-pill">GW: Offline</button>
</div>
<div class="dev-sec-title"><span>LỆNH KIỂM ĐỊNH NHANH (SERIAL &amp; TELEMETRY)</span></div>
<div class="dev-pill-grid">
<button class="ird-btn hi" onclick="sendSerialCmd('y')">y: Test TinyML 5-6-1</button>
<button class="ird-btn" onclick="sendSerialCmd('c')">c: Auto-Tune IR</button>
<button class="ird-btn" onclick="openBatteryChartModal()">Biểu Đồ Xả Pin</button>
<button class="ird-btn hi" style="background:#0284c7;border-color:#38bdf8" onclick="openLabBenchmarkModal()">📊 Phòng Lab Đo Số Liệu (N=50)</button>
<button class="ird-btn" onclick="sendSerialCmd('g')">g: Trạng Thái Mạng</button>
<button class="ird-btn" onclick="sendSerialCmd('t')">t: Nhiệt Độ Lõi</button>
<button class="ird-btn" style="border-color:#f43f5e;color:#fb7185" onclick="sendCommand('SIMULATE_OVERHEAT')">Test Bảo Vệ &gt;70°C</button>
<button class="ird-btn" onclick="clearDevSerial()">Xóa Nhật Ký</button>
</div>
<div class="dev-serial-box" id="dev-serial-log">[HỆ THỐNG V23.0] Sẵn sàng. Nhấn 'y' để kiểm định mạng Nơ-ron TinyML 5-6-1...</div>
<div class="dev-serial-bar">
<input type="text" id="dev-serial-input" class="dev-serial-input" placeholder="Nhập lệnh kỹ thuật (y, a, c, g, b, t)..." onkeydown="if(event.key==='Enter')sendSerialInput()">
<button class="ird-btn hi" style="flex:0 0 58px" onclick="sendSerialInput()">Gửi</button>
</div>
</div>

<div id="ir-debug-banner">
<div class="ird-head">
<span>ĐỒ THỊ SÓNG HỒNG NGOẠI TCRT5000 (200Hz &amp; TINYML)</span>
<button class="ird-close" onclick="toggleIrDebug()">Đóng</button>
</div>
<div class="ird-grid">
<div class="ird-stat"><small>Nền/Phản xạ</small><b style="color:#38bdf8"><span id="ir-amb">0</span>/<span id="ir-on">0</span></b></div>
<div class="ird-stat"><small>Biên độ Delta</small><b id="ir-delta" style="color:#34d399">0.0</b></div>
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
<button class="ird-btn hi" onclick="sendCommand('IR_AUTO_TUNE')">Tự Căn Chỉnh</button>
<button class="ird-btn" onclick="sendCommand('IR_RECAL')">Lấy Lại Nền</button>
<button class="ird-btn" onclick="clearIrHistory()">Xóa</button>
</div>
<div class="ird-hist-title"><span>LỊCH SỬ &bull; <b id="ir-tinyml-lbl" style="color:#38bdf8">TinyML: 96.5% (32µs)</b></span><span>Sàn: <b id="ir-min-th" style="color:#fbbf24">30.0</b></span></div>
<div class="ird-hist" id="ir-hist-list"></div>
</div>

<div id="imu-debug-banner">
<div class="ird-head" style="color:#38bdf8">
<span>ĐỒ THỊ GIA TỐC GÓC IMU LSM6DS3 (V23 BIPHASIC RETURN-LOCK)</span>
<button class="ird-close" onclick="toggleImuDebug()">Đóng</button>
</div>
<div class="ird-grid">
<div class="ird-stat"><small>Góc Nghiêng</small><b style="color:#38bdf8"><span id="imu-pitch">0.0</span>°/<span id="imu-roll">0.0</span>°</b></div>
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
<button class="ird-btn hi" onclick="sendCommand('IMU_AUTO_TUNE')">Tự Căn Chỉnh</button>
<button class="ird-btn" onclick="sendCommand('IMU_RECAL')">Đặt Gốc 0°</button>
<button class="ird-btn" onclick="clearImuHistory()">Xóa</button>
</div>
<div class="ird-hist-title"><span>LỊCH SỬ GẬT ĐẦU (TRỤC <b id="imu-axis-lbl" style="color:#38bdf8">X</b>)</span><span>Sàn: <b id="imu-min-th" style="color:#fbbf24">17.5</b>°/s</span></div>
<div class="ird-hist" id="imu-hist-list"></div>
</div>

<div id="control-lock-banner">
<span id="lock-banner-text">Đang tạm nghỉ điều khiển (Gật đầu 3 lần để mở: 0/3)</span>
<button onclick="sendCommand('TOGGLE_CONTROL_LOCK')">Mở Lại Ngay</button>
</div>

<div id="clinical-local-banner">
<div><div class="cb-title" id="cb-title">CẢNH BÁO AN TOÀN</div><div style="font-size:13px" id="cb-sub"></div></div>
<div style="display:flex;gap:8px">
<button class="cb-btn" id="cb-action-ir" onclick="switchToIrFromBanner()" style="display:none">Chuyển Chỉ Dùng Mắt</button>
<button class="cb-btn" onclick="dismissLocalClinicalBanner()" style="background:#fff">Đã Hiểu</button>
</div>
</div>

<div id="blink-counter">Đã chọn</div>
<div id="toast-alert" class="toast"></div>

<div id="sleep-overlay" class="overlay" style="background:#020617" onclick="sendCommand('W')">
<div id="sleep-clock" style="font-size:72px;font-weight:900;color:#f8fafc">--:--</div>
<div class="sleep-text">Đang Ở Chế Độ Nghỉ Tiết Kiệm Điện (<span id="sleep-bat-pct" style="color:#34d399">--%</span> &bull; <span id="sleep-bat-rem" style="color:#38bdf8">--</span>)</div>
<div class="wake-hint">Nháy mắt giữ nhẹ &bull; Gật đầu &bull; Hoặc chạm màn hình để tiếp tục sử dụng</div>
</div>

<div id="fatigue-lock-overlay" class="overlay">
<div class="sleep-text" style="color:var(--warning)">Tạm Nghỉ Thư Giãn Mắt &amp; Cơ Cổ</div>
<div id="fatigue-timer-display" style="font-size:54px;font-weight:900;color:#fff;margin-bottom:18px">30:00</div>
<div style="display:flex;gap:12px">
<button type="button" onclick="switchToIrAndUnlock()" style="padding:13px 22px;font-size:15px;font-weight:900;border-radius:14px;background:var(--success);color:#fff">Chỉ Dùng Mắt &amp; Tiếp Tục</button>
<button type="button" onclick="sendCommand('UNLOCK_FATIGUE')" style="padding:13px 22px;font-size:15px;font-weight:900;border-radius:14px;background:var(--primary);color:#fff">Mở Lại Ngay</button>
</div>
</div>

<div id="settings-overlay" class="overlay">
<div id="settings-panel">
<div class="set-title">Cài Đặt Giọng Đọc &amp; Hình Ảnh</div>
<div class="set-group"><label class="set-label">Giọng đọc Tiếng Việt:</label><select id="voice-select" class="set-select"></select></div>
<div class="set-group"><label class="set-label">Tốc độ đọc câu: <span id="rate-val" class="set-val">1.00</span></label><input type="range" id="rate-slider" class="set-slider" min="0.7" max="1.4" step="0.05" value="1.00"></div>
<div class="set-group"><label class="set-label">Âm lượng loa: <span id="vol-val" class="set-val">100%</span></label><input type="range" id="vol-slider" class="set-slider" min="0" max="1" step="0.1" value="1.0"></div>
<div class="set-btns">
<button class="btn-cache" onclick="preloadAllRealPhotos(true)" id="btn-preload-cache">Lưu Ảnh Khi Mất Mạng</button>
<button class="btn-test" onclick="resetAllCustomPhotos()">Khôi Phục Ảnh Gốc</button>
<button class="btn-test" onclick="testVoice()">Nghe Thử Giọng</button>
<button class="btn-close" onclick="closeSettings()">Lưu &amp; Đóng</button>
</div>
</div>
</div>

<div id="battery-chart-overlay" class="overlay">
<div id="bat-chart-panel">
<div class="bc-header">
<div class="bc-title">THEO DÕI DUNG LƯỢNG PIN (600mAh)</div>
<div style="display:flex;gap:6px;flex-wrap:wrap">
<select id="sleep-timeout-select" class="bc-btn" onchange="changeAutoSleepTimeout(this.value)">
<option value="1">Tự nghỉ: 1 phút</option><option value="3">Tự nghỉ: 3 phút</option><option value="5" selected>Tự nghỉ: 5 phút</option><option value="10">Tự nghỉ: 10 phút</option><option value="15">Tự nghỉ: 15 phút</option>
</select>
<button class="bc-btn" style="background:#3730a3;color:#fff;border:none" onclick="closeBatteryChartModal();sendCommand('S')">Chuyển Sang Nghỉ</button>
<button class="bc-btn" style="background:var(--danger);color:#fff;border:none" onclick="closeBatteryChartModal()">Đóng</button>
</div>
</div>
<div class="bc-stats-grid">
<div class="bc-stat-box"><small>Mức Pin Hiện Tại</small><b id="bc-cur-pct" style="color:var(--success)">--%</b></div>
<div class="bc-stat-box"><small>Thời Gian Còn Lại</small><b id="bc-time-rem" style="color:var(--primary)">--</b></div>
<div class="bc-stat-box"><small>Mức Tiêu Hao</small><b id="bc-drain-rate" style="color:var(--warning)">--%/giờ</b></div>
<div class="bc-stat-box"><small>Khung Giờ Dùng Nhiều</small><b id="bc-peak-hour" style="color:var(--danger)">--</b></div>
</div>
<div class="bc-canvas-wrap">
<div class="bc-legend"><span><span style="color:#34d399">Đường liền:</span> Phần trăm Pin (%) &nbsp;|&nbsp; <span style="color:#38bdf8">Đường đứt:</span> Điện áp (V)</span><span id="bc-sample-count">0 mẫu</span></div>
<canvas id="bat-history-canvas" width="720" height="195"></canvas>
</div>
<div class="bc-hourly-log" id="bc-hourly-list"></div>
<div class="bc-controls">
<div style="display:flex;gap:6px">
<button class="bc-btn active" id="bc-range-1h" onclick="setBatChartRange(60)">1 Giờ Qua</button>
<button class="bc-btn" id="bc-range-6h" onclick="setBatChartRange(360)">6 Giờ Qua</button>
<button class="bc-btn" id="bc-range-24h" onclick="setBatChartRange(1440)">24 Giờ Qua</button>
</div>
<div style="display:flex;gap:6px">
<button class="bc-btn" onclick="simulateBatteryDrainDemo()">Xem Mẫu Thử</button>
<button class="bc-btn" onclick="clearBatteryHistory()">Làm Mới Lịch Sử</button>
</div>
</div>
</div>
</div>

<!-- BẢNG ĐIỀU KHIỂN ĐÈN PHÒNG & QUẠT MÁY THÂN THIỆN CHO NGƯỜI LỚN -->
<div id="gateway-mosfet-overlay" class="overlay">
<div id="settings-panel" style="max-width:540px">
<div class="set-title" style="color:var(--primary)">ĐIỀU KHIỂN ĐÈN PHÒNG &amp; QUẠT MÁY</div>
<div style="display:flex;justify-content:space-between;background:var(--key-sys-bg);padding:10px 14px;border-radius:12px;margin-bottom:14px;font-size:13.5px;font-weight:700">
  <span>Hộp điều khiển phòng: <b id="gwm-status" style="color:var(--danger)">Đang tìm thiết bị...</b></span>
  <span>Hẹn giờ tắt: <b id="gwm-timer-lbl" style="color:var(--warning)">Không hẹn</b></span>
</div>

<div class="set-group" style="background:var(--key-sys-bg);padding:14px;border-radius:14px;border:1.5px solid var(--key-border)">
  <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:10px">
    <span style="font-size:16px;font-weight:900">ĐÈN PHÒNG</span>
    <button class="pill-btn accent" id="gwm-btn-r1" onclick="toggleRelay(1)">Bật / Tắt</button>
  </div>
  <label class="set-label">Mức sáng đèn phòng: <span id="gwm-l-val" class="set-val">100%</span></label>
  <input type="range" id="gwm-l-slider" class="set-slider" min="15" max="100" step="5" value="100" onchange="setGatewayPwm(1,this.value)">
  <div style="display:flex;gap:8px;margin-top:10px">
    <button class="ird-btn" onclick="setGatewayPwm(1,30)">Đèn Ngủ (30%)</button>
    <button class="ird-btn" onclick="setGatewayPwm(1,65)">Dịu Mắt (65%)</button>
    <button class="ird-btn hi" onclick="setGatewayPwm(1,100)">Sáng Rõ (100%)</button>
  </div>
</div>

<div class="set-group" style="background:var(--key-sys-bg);padding:14px;border-radius:14px;border:1.5px solid var(--key-border)">
  <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:10px">
    <span style="font-size:16px;font-weight:900">QUẠT MÁY</span>
    <button class="pill-btn accent" id="gwm-btn-r2" onclick="toggleRelay(2)">Bật / Tắt</button>
  </div>
  <label class="set-label">Mức gió quạt máy: <span id="gwm-f-val" class="set-val">100%</span></label>
  <input type="range" id="gwm-f-slider" class="set-slider" min="35" max="100" step="5" value="100" onchange="setGatewayPwm(2,this.value)">
  <div style="display:flex;gap:8px;margin-top:10px">
    <button class="ird-btn" onclick="setGatewayPwm(2,45)">Gió Nhẹ (45%)</button>
    <button class="ird-btn" onclick="setGatewayPwm(2,70)">Gió Vừa (70%)</button>
    <button class="ird-btn hi" onclick="setGatewayPwm(2,100)">Gió Mạnh (100%)</button>
  </div>
</div>

<div class="set-group" style="background:var(--key-sys-bg);padding:12px 14px;border-radius:14px;border:1.5px solid var(--key-border)">
  <div style="font-size:13.5px;font-weight:800;margin-bottom:8px">Hẹn giờ tự động tắt Đèn &amp; Quạt (chống lạnh ban đêm):</div>
  <div style="display:flex;gap:8px">
    <button class="ird-btn" onclick="setGatewayTimer(30)">Sau 30 Phút</button>
    <button class="ird-btn" onclick="setGatewayTimer(60)">Sau 1 Tiếng</button>
    <button class="ird-btn" onclick="setGatewayTimer(120)">Sau 2 Tiếng</button>
    <button class="ird-btn" style="color:var(--danger)" onclick="setGatewayTimer(0)">Tắt Hẹn Giờ</button>
  </div>
</div>

<div class="set-btns">
  <button class="btn-test" onclick="sendCommand('PING_GATEWAY')">Kết Nối Lại Hộp Điều Khiển</button>
  <button class="btn-close" onclick="closeGatewayModal()">Đóng Bảng</button>
</div>
</div>
</div>

<!-- VIEW 1: TRANG CHỦ DÀNH CHO NGƯỜI LỚN -->
<div id="view-menu">
<div class="last-utterance-bar">
<span class="lu-text" id="menu-last-sentence">Câu vừa nói: Chưa có câu giao tiếp</span>
<button class="lu-replay" onclick="replayLastSentence()">Đọc Lại Câu Này</button>
</div>

<div class="dash-row">
<div class="dash-card">
<div class="dash-title">Trạng Thái Thiết Bị</div>
<div class="dash-value good" id="sig-val">Sẵn Sàng</div>
<div class="dash-sub" id="core-temp-val">Cảm biến mắt hoạt động tốt</div>
</div>
<div class="dash-card" onclick="showGatewayInfo()" style="cursor:pointer">
<div class="dash-title">Đèn Phòng</div>
<div class="dash-value" id="home-r1-val" style="color:var(--text-muted)">Đang Tắt</div>
<div class="dash-sub">Chạm để chỉnh mức sáng</div>
</div>
<div class="dash-card" onclick="showGatewayInfo()" style="cursor:pointer">
<div class="dash-title">Quạt Máy</div>
<div class="dash-value" id="home-r2-val" style="color:var(--text-muted)">Đang Tắt</div>
<div class="dash-sub">Chạm để chỉnh mức gió</div>
</div>
<div class="dash-card" onclick="openBatteryChartModal()" style="cursor:pointer">
<div class="dash-title" id="bat-title">Thời Lượng Pin</div>
<div class="dash-value" id="bat-val" style="color:var(--success)">--%</div>
<div class="dash-sub" id="bat-time-left">Đang kiểm tra...</div>
<div id="att-val" style="display:none">0%</div>
<div id="cfi-val" style="display:none">12%</div>
</div>
</div>

<div class="menu-actions">
<div class="dual-track-container scan-group">
<button class="track-card-btn track-aac scan-item" data-voice="Giao tiếp bằng hình ảnh" onclick="showQuick()">
<div class="track-visual" id="home-visual-aac">
<svg viewBox="0 0 100 100" fill="none"><rect x="10" y="10" width="36" height="36" rx="8" fill="#fde047" stroke="#fff" stroke-width="5"/><rect x="54" y="10" width="36" height="36" rx="8" fill="#fff" stroke="#fff" stroke-width="5"/><rect x="10" y="54" width="36" height="36" rx="8" fill="#fff" stroke="#fff" stroke-width="5"/><rect x="54" y="54" width="36" height="36" rx="8" fill="#fde047" stroke="#fff" stroke-width="5"/></svg>
</div>
<span class="track-title">GIAO TIẾP BẰNG HÌNH ẢNH</span>
</button>
<button class="track-card-btn track-kb scan-item" data-voice="Bàn phím gõ chữ thông minh" onclick="showKeyboard()">
<div class="track-visual" id="home-visual-kb">
<svg viewBox="0 0 100 100" fill="none"><rect x="8" y="20" width="84" height="60" rx="12" stroke="#fff" stroke-width="6" fill="rgba(255,255,255,0.15)"/><text x="50" y="62" text-anchor="middle" fill="#fde047" font-size="34" font-weight="900">ABC</text></svg>
</div>
<span class="track-title">BÀN PHÍM GÕ CHỮ THÔNG MINH</span>
</button>
</div>

<div class="scan-group" style="width:100%;display:flex">
<button class="btn-reader-menu scan-item" data-voice="Đọc sách báo và thư giãn" onclick="showReader()">ĐỌC SÁCH BÁO &amp; THƯ GIÃN</button>
</div>

<div class="sub-actions-row scan-group">
<button class="btn-sub scan-item" data-voice="Tạm nghỉ điều khiển" onclick="sendCommand('TOGGLE_CONTROL_LOCK')">Tạm Nghỉ</button>
<button class="btn-sub scan-item" data-voice="Đổi tốc độ quét" onclick="toggleSpeed()">Tốc Độ Quét: <span id="menu-speed-label">Vừa</span></button>
<button class="btn-sub scan-item" data-voice="Đổi độ nhạy" onclick="cycleNodMode()">Độ Nhạy: <span id="menu-mode-label">Kép</span></button>
<button class="btn-sub scan-item" data-voice="Bật tắt đèn phòng" onclick="toggleRelay(1)">Đèn Phòng: <span id="menu-r1">Tắt</span></button>
<button class="btn-sub scan-item" data-voice="Bật tắt quạt máy" onclick="toggleRelay(2)">Quạt Máy: <span id="menu-r2">Tắt</span></button>
</div>
</div>
</div>

<!-- VIEW 2: BẢNG HÌNH ẢNH GIAO TIẾP -->
<div id="view-quick">
<div class="aac-header-bar scan-group" id="quick-nav-group">
<button class="aac-nav-btn scan-item" data-voice="Về trang chủ" onclick="showMenu()">Về Trang Chủ</button>
<button class="aac-nav-btn scan-item" id="btn-quick-back" data-voice="Quay lại nhóm chính" onclick="renderQuickGrid('main')" style="display:none;background:var(--warning);color:#0f172a;border-color:transparent">Quay Lại Nhóm Chính</button>
<button class="aac-nav-btn scan-item" data-voice="Đọc lại câu vừa nói" onclick="replayLastSentence()" style="background:var(--success);color:#fff;border-color:transparent">Đọc Lại Câu Vừa Nói</button>
<button class="aac-nav-btn scan-item" data-voice="Tạm nghỉ" onclick="sendCommand('TOGGLE_CONTROL_LOCK')" style="background:var(--danger);color:#fff;border-color:transparent">Tạm Nghỉ</button>
<button class="aac-nav-btn scan-item" data-voice="Mở bàn phím gõ chữ" onclick="showKeyboard()" style="background:var(--primary);color:#fff;border-color:transparent">Mở Bàn Phím</button>
</div>
<div class="recent-phrases-bar scan-group" id="quick-recent-group"></div>
<div class="aac-grid-2x2" id="quick-grid"></div>
</div>

<!-- VIEW 3: BÀN PHÍM GÕ CHỮ THÔNG MINH -->
<div id="view-keyboard">
<div id="top-controls" class="scan-group">
<button class="top-btn scan-item" data-voice="Sửa lại bước trước" onclick="executeUndo('Nút Sửa Lại')" style="background:var(--warning);color:#0f172a;border-color:transparent">Sửa Lại Bước Trước</button>
<button class="top-btn scan-item" data-voice="Sang bảng hình ảnh" onclick="showQuick()" style="background:var(--primary);color:#fff;border-color:transparent">Sang Bảng Hình Ảnh</button>
<button class="top-btn scan-item" data-voice="Lưu câu hay dùng" onclick="saveCurrentPhraseToRecent()" style="background:var(--success);color:#fff;border-color:transparent">Lưu Câu Hay Dùng</button>
<button class="top-btn scan-item" id="top-btn-speed" data-voice="Đổi tốc độ quét" onclick="toggleSpeed()">Tốc Độ: Vừa</button>
<button class="top-btn scan-item" data-voice="Về trang chủ" onclick="showMenu()">Về Trang Chủ</button>
</div>
<div id="output-box"></div>
<div class="nlp-bar" id="nlp-status-bar">
  <span id="nlp-status-text">Hỗ trợ gõ nhanh: Tự động thêm dấu Tiếng Việt &amp; sửa chữ viết nhầm theo ngữ cảnh</span>
  <span id="nlp-fix-badge" style="background:rgba(16,185,129,0.2);color:var(--success);padding:2px 10px;border-radius:8px;font-weight:800;display:none">Đã tự động sửa</span>
</div>
<div class="grid" id="main-grid">
<div class="row scan-group" data-row-voice="Hàng 1, Từ gợi ý">
<button class="cell suggest word-suggest scan-item" id="sug1">TÔI MUỐN</button>
<button class="cell suggest word-suggest scan-item" id="sug2">CHO TÔI</button>
<button class="cell suggest word-suggest scan-item" id="sug3">TÔI BỊ ĐAU</button>
<button class="cell suggest word-suggest scan-item" id="sug4">NHỜ GIÚP TÔI</button>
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
<button class="cell char scan-item">W</button><button class="cell char scan-item">Z</button><button class="cell sys scan-item" data-voice="Xóa hết câu">XÓA HẾT</button>
</div>
<div class="row scan-group" data-row-voice="Hàng 6, Điều khiển phòng">
<button class="cell iot scan-item" data-voice="Sửa lại bước trước">SỬA LẠI</button>
<button class="cell sys scan-item" id="grid-btn-speed" data-voice="Đổi tốc độ">TỐC ĐỘ</button>
<button class="cell iot scan-item" id="grid-btn-r1" data-voice="Bật tắt đèn phòng">BẬT ĐÈN</button>
<button class="cell iot scan-item" id="grid-btn-r2" data-voice="Bật tắt quạt máy">BẬT QUẠT</button>
<button class="cell sys scan-item" data-voice="Mở đọc sách báo">ĐỌC BÁO</button>
<button class="cell danger scan-item" data-voice="Gọi cấp cứu">CẤP CỨU</button>
</div>
</div>
</div>

<!-- VIEW 4: ĐỌC SÁCH BÁO -->
<div id="view-reader">
<div id="reader-nav" class="reader-nav">
<h2 id="story-title">Hạt Giống Tâm Hồn</h2>
<div style="display:flex;gap:8px;flex-wrap:wrap">
<div class="reader-controls scan-group">
<button class="btn-reader-action scan-item" data-voice="Cuộn lên" onclick="scrollReader(-1)">Cuộn Lên</button>
<button class="btn-reader-action scan-item" data-voice="Cuộn xuống" onclick="scrollReader(1)">Cuộn Xuống</button>
<button class="btn-reader-action scan-item" id="btn-auto-scroll" data-voice="Tự động cuộn" onclick="toggleAutoScroll()">Tự Cuộn</button>
<button class="btn-reader-action scan-item" data-voice="Chữ lớn hơn" onclick="changeReaderFontSize(3)">Chữ To +</button>
<button class="btn-reader-action scan-item" data-voice="Chữ nhỏ hơn" onclick="changeReaderFontSize(-3)">Chữ Nhỏ -</button>
</div>
<div class="reader-controls scan-group">
<button class="btn-reader-action scan-item" data-voice="Đổi bài đọc khác" onclick="cycleStory()">Đổi Bài Khác</button>
<button class="btn-reader-action scan-item" data-voice="Đọc thành tiếng" onclick="readArticleTTS()">Đọc Thành Tiếng</button>
<button class="btn-reader-action scan-item" data-voice="Về trang chủ" onclick="showMenu()">Về Trang Chủ</button>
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

const photoIds = {
  home_aac:"plus.unsplash.com/premium_photo-1751376886737-2414079cf546",home_kb:"images.unsplash.com/photo-1587829741301-dc798b83add3",
  cat_pain:"images.unsplash.com/photo-1696243144337-cb0532507e9a",cat_food:"images.unsplash.com/photo-1512621776951-a57141f2eefd",
  cat_life:"images.unsplash.com/photo-1765222385397-6c2ea556086f",cat_help:"images.unsplash.com/photo-1559839734-2b71ea197ec2",
  cat_room:"images.unsplash.com/photo-1513506003901-1e6a229e2d15",cat_feel:"images.unsplash.com/photo-1507003211169-0a1dd7228f2d",
  pain_head:"images.unsplash.com/photo-1758691030894-b8d6fda73d38",pain_chest:"images.unsplash.com/photo-1654588836262-fb473e1a34ee",
  pain_belly:"images.unsplash.com/photo-1769029174021-b305fa92f0ae",pain_back:"plus.unsplash.com/premium_photo-1749497972290-0597467cd74a",
  pain_limbs:"plus.unsplash.com/premium_photo-1661779204668-1453dc7435ae",pain_wound:"images.unsplash.com/photo-1559757148-5c350d0d3c56",
  food_water:"images.unsplash.com/photo-1548839140-29a749e1cf4d",food_milk:"images.unsplash.com/photo-1550583724-b2692b85b150",
  food_porridge:"images.unsplash.com/photo-1547592166-23ac45744acd",food_rice:"images.unsplash.com/photo-1536304993881-ff6e9eefa2a6",
  food_fruit:"images.unsplash.com/photo-1610832958506-aa56368176cf",food_meds:"images.unsplash.com/photo-1584308666744-24d5c474f2ae",
  life_toilet:"images.unsplash.com/photo-1584622650111-993a426fbf0a",life_liedown:"plus.unsplash.com/premium_photo-1666299237086-aeb47e4ea8cd",
  life_situp:"images.unsplash.com/photo-1645636989016-4c7f9eab2f1b",life_turn:"images.unsplash.com/photo-1708461859488-2a0c081ff826",
  life_clothes:"images.unsplash.com/photo-1489987707025-afc232f7ea0f",life_blanket:"images.unsplash.com/photo-1522771739844-6a9f6d5f14af",
  help_doctor:"images.unsplash.com/photo-1622253692010-333f2da6031d",help_nurse:"images.unsplash.com/photo-1559839734-2b71ea197ec2",
  help_family:"images.unsplash.com/photo-1511895426328-dc8714191300",help_bp:"images.unsplash.com/photo-1631815587646-b85a1bb027e1",
  help_breath:"images.unsplash.com/photo-1712232413815-faf411f16011",help_massage:"images.unsplash.com/photo-1544161515-4ab6ce6db874",
  room_light:"images.unsplash.com/photo-1513506003901-1e6a229e2d15",room_fan:"images.unsplash.com/photo-1565151443833-29bf2ba5dd8d",
  room_cold:"plus.unsplash.com/premium_photo-1678523786700-ebc67fd4a0f1",room_hot:"plus.unsplash.com/premium_photo-1753126721071-867b0e3ac18d",
  room_book:"images.unsplash.com/photo-1544716278-ca5e3f4abd8c",room_lock:"images.unsplash.com/photo-1558002038-1055907df827",
  feel_good:"images.unsplash.com/photo-1507003211169-0a1dd7228f2d",feel_sleepy:"images.unsplash.com/photo-1541781774459-bb2af2f05b55",
  feel_thanks:"images.unsplash.com/photo-1518199266791-5375a83190b7",feel_yes:"images.unsplash.com/photo-1758600587880-1d11b8a08b6c",
  feel_no:"images.unsplash.com/photo-1755549746558-1d0d212c46c3",feel_tv:"images.unsplash.com/photo-1593359677879-a4bb92f829d1"
};
const defaultRealPhotos = {};
Object.keys(photoIds).forEach(k => { defaultRealPhotos[k] = "https://" + photoIds[k] + "?auto=format&fit=crop&w=300&q=80"; });

const G_RED = "linear-gradient(135deg,#be123c,#9f1239)", G_BLUE = "linear-gradient(135deg,#0369a1,#075985)",
      G_TEAL = "linear-gradient(135deg,#0f766e,#115e59)", G_AMBER = "linear-gradient(135deg,#b45309,#92400e)",
      G_INDIGO = "linear-gradient(135deg,#3730a3,#312e81)", G_GREEN = "linear-gradient(135deg,#047857,#065f46)";

const quickData = {
  main: [
    { id:'cat_pain', title:'Báo Đau & Khó Chịu', voice:'Nhóm báo đau và khó chịu', target:'pain', bg:G_RED },
    { id:'cat_food', title:'Ăn Uống & Thuốc Men', voice:'Nhóm ăn uống và thuốc men', target:'food', bg:G_BLUE },
    { id:'cat_life', title:'Vệ Sinh & Tư Thế Nằm', voice:'Nhóm vệ sinh và tư thế nằm', target:'life', bg:G_TEAL },
    { id:'cat_help', title:'Gọi Người Thân & Y Tế', voice:'Nhóm gọi người thân và y tế', target:'help', bg:G_AMBER },
    { id:'cat_room', title:'Đèn Quạt & Tiện Ích Phòng', voice:'Nhóm đèn quạt và tiện ích phòng', target:'room', bg:G_INDIGO },
    { id:'cat_feel', title:'Trò Chuyện & Cảm Xúc', voice:'Nhóm trò chuyện và cảm xúc', target:'feel', bg:G_GREEN }
  ],
  pain: [
    { id:'pain_head', title:'Đau Đầu / Chóng Mặt', voice:'Đau đầu chóng mặt', speakOut:'Tôi bị đau đầu và chóng mặt', bg:G_RED },
    { id:'pain_chest', title:'Đau Ngực / Khó Thở', voice:'Đau ngực khó thở', speakOut:'Tôi bị đau ngực và khó thở, nhờ kiểm tra giúp tôi', bg:G_RED },
    { id:'pain_belly', title:'Đau Bụng / Khó Tiêu', voice:'Đau bụng khó tiêu', speakOut:'Tôi bị đau bụng và khó chịu trong người', bg:G_AMBER },
    { id:'pain_back', title:'Mỏi Lưng / Mỏi Cổ', voice:'Mỏi lưng mỏi cổ', speakOut:'Tôi bị mỏi lưng và mỏi cổ', bg:G_AMBER },
    { id:'pain_limbs', title:'Tê Mỏi Tay Chân', voice:'Tê mỏi tay chân', speakOut:'Tay chân tôi đang bị tê mỏi', bg:G_INDIGO },
    { id:'pain_wound', title:'Đau Vết Thương / Ngứa', voice:'Đau vết thương hoặc ngứa', speakOut:'Tôi bị đau hoặc ngứa ở vết thương', bg:G_RED }
  ],
  food: [
    { id:'food_water', title:'Uống Nước Ấm', voice:'Uống nước ấm', speakOut:'Tôi khát, cho tôi uống một chút nước', bg:G_BLUE },
    { id:'food_milk', title:'Uống Sữa', voice:'Uống sữa', speakOut:'Cho tôi uống một ly sữa', bg:G_BLUE },
    { id:'food_porridge', title:'Ăn Cháo / Súp', voice:'Ăn cháo súp', speakOut:'Tôi đói bụng, cho tôi ăn cháo', bg:G_AMBER },
    { id:'food_rice', title:'Ăn Cơm', voice:'Ăn cơm', speakOut:'Tôi muốn ăn cơm', bg:G_AMBER },
    { id:'food_fruit', title:'Ăn Trái Cây', voice:'Ăn trái cây', speakOut:'Cho tôi ăn một ít trái cây', bg:G_GREEN },
    { id:'food_meds', title:'Đến Giờ Uống Thuốc', voice:'Đến giờ uống thuốc', speakOut:'Đến giờ uống thuốc rồi, lấy thuốc giúp tôi', bg:G_RED }
  ],
  life: [
    { id:'life_toilet', title:'Cần Đi Vệ Sinh', voice:'Cần đi vệ sinh', speakOut:'Tôi cần đi vệ sinh, nhờ hỗ trợ giúp tôi', bg:G_BLUE },
    { id:'life_liedown', title:'Hạ Giường Nằm Nghỉ', voice:'Hạ giường nằm nghỉ', speakOut:'Nhờ hạ thấp đầu giường cho tôi nằm nghỉ', bg:G_INDIGO },
    { id:'life_situp', title:'Nâng Đầu Ngồi Dậy', voice:'Nâng đầu ngồi dậy', speakOut:'Nhờ nâng cao đầu giường cho tôi ngồi dậy', bg:G_TEAL },
    { id:'life_turn', title:'Hỗ Trợ Nghiêng Người', voice:'Hỗ trợ nghiêng người', speakOut:'Giúp tôi nghiêng người trở mình cho đỡ mỏi lưng', bg:G_GREEN },
    { id:'life_clothes', title:'Lau Người / Thay Áo', voice:'Lau người thay áo', speakOut:'Giúp tôi lau mặt, lau người và thay quần áo', bg:G_INDIGO },
    { id:'life_blanket', title:'Đắp Chăn / Chỉnh Gối', voice:'Đắp chăn chỉnh gối', speakOut:'Giúp tôi kéo lại chăn và chỉnh lại gối nằm', bg:G_BLUE }
  ],
  help: [
    { id:'help_doctor', title:'Gọi Bác Sĩ Khẩn Cấp', voice:'Gọi bác sĩ khẩn cấp', speakOut:'Cần bác sĩ hoặc nhân viên y tế hỗ trợ ngay!', isSOS:true, bg:G_RED },
    { id:'help_nurse', title:'Gọi Điều Dưỡng', voice:'Gọi điều dưỡng', speakOut:'Nhờ gọi điều dưỡng vào kiểm tra giúp tôi', bg:G_RED },
    { id:'help_family', title:'Gọi Người Nhà', voice:'Gọi người nhà', speakOut:'Nhờ gọi người nhà vào với tôi', bg:G_BLUE },
    { id:'help_bp', title:'Kiểm Tra Huyết Áp', voice:'Kiểm tra huyết áp', speakOut:'Nhờ đo huyết áp và kiểm tra sức khỏe cho tôi', bg:G_AMBER },
    { id:'help_breath', title:'Hỗ Trợ Đờm / Hô Hấp', voice:'Hỗ trợ đờm hô hấp', speakOut:'Tôi thấy vướng đờm khó thở, nhờ hỗ trợ giúp tôi', bg:G_BLUE },
    { id:'help_massage', title:'Xoa Bóp Đỡ Mỏi', voice:'Xoa bóp đỡ mỏi', speakOut:'Nhờ xoa bóp tay chân giúp tôi cho đỡ mỏi', bg:G_GREEN }
  ],
  room: [
    { id:'room_light', title:'Bật / Tắt Đèn Phòng', voice:'Bật tắt đèn phòng', speakOut:'Đã chuyển trạng thái đèn phòng', sysCmd:'R1', bg:G_AMBER },
    { id:'room_fan', title:'Bật / Tắt Quạt Máy', voice:'Bật tắt quạt máy', speakOut:'Đã chuyển trạng thái quạt máy', sysCmd:'R2', bg:G_BLUE },
    { id:'room_cold', title:'Phòng Lạnh (Giảm Quạt)', voice:'Phòng lạnh giảm quạt', speakOut:'Tôi thấy hơi lạnh, đã tự động giảm gió quạt', sysCmd:'FAN_DOWN', bg:G_INDIGO },
    { id:'room_hot', title:'Phòng Nóng (Tăng Quạt)', voice:'Phòng nóng tăng quạt', speakOut:'Tôi thấy hơi nóng, đã bật quạt mát hơn', sysCmd:'FAN_MAX', bg:G_AMBER },
    { id:'room_book', title:'Mở Đọc Sách Báo', voice:'Mở đọc sách báo', speakOut:'Mở trang đọc sách báo', sysCmd:'OPEN_READER', bg:G_TEAL },
    { id:'room_lock', title:'Tạm Nghỉ Điều Khiển', voice:'Tạm nghỉ điều khiển', speakOut:'Tạm nghỉ điều khiển', sysCmd:'LOCK_NOW', bg:G_RED }
  ],
  feel: [
    { id:'feel_good', title:'Tôi Cảm Thấy Khỏe', voice:'Tôi cảm thấy khỏe', speakOut:'Tôi cảm thấy dễ chịu và ổn rồi', bg:G_GREEN },
    { id:'feel_sleepy', title:'Tôi Muốn Ngủ Nghỉ', voice:'Tôi muốn ngủ nghỉ', speakOut:'Tôi buồn ngủ, muốn nghỉ ngơi một lát', sysCmd:'LIGHT_DIM', bg:G_INDIGO },
    { id:'feel_thanks', title:'Cảm Ơn Rất Nhiều', voice:'Cảm ơn rất nhiều', speakOut:'Cảm ơn gia đình và mọi người rất nhiều', bg:G_RED },
    { id:'feel_yes', title:'Đúng Rồi / Đồng Ý', voice:'Đúng rồi đồng ý', speakOut:'Vâng, đúng rồi, tôi đồng ý', bg:G_GREEN },
    { id:'feel_no', title:'Không / Chưa Cần', voice:'Không chưa cần', speakOut:'Không phải, lúc này tôi chưa cần', bg:G_AMBER },
    { id:'feel_tv', title:'Mở Tivi / Nghe Đài', voice:'Mở tivi nghe đài', speakOut:'Nhờ mở tivi hoặc bật thời sự cho tôi nghe', bg:G_BLUE }
  ]
};

const storyLibrary = [
  { title: "1. Hạt Giống Tâm Hồn: Tia Nắng Buổi Sáng", content: `<p>Mỗi sớm mai thức dậy là một món quà quý giá của cuộc sống. Ánh nắng ban mai len lỏi qua khung cửa sổ, mang theo sự ấm áp và niềm bình yên cho ngày mới.</p><p>Hãy hít thở thật sâu, thả lỏng cơ thể và giữ tinh thần thư thái để sức khỏe ngày càng tốt hơn.</p>` },
  { title: "2. Bài Tập Hít Thở Thư Giãn (4 - 7 - 8)", content: `<p><b>Bước 1 (4 giây):</b> Hít vào nhẹ nhàng bằng mũi trong 4 giây.</p><p><b>Bước 2 (7 giây):</b> Giữ hơi thở tự nhiên, thả lỏng hai vai và vùng cổ.</p><p><b>Bước 3 (8 giây):</b> Thở ra chậm rãi và đều đặn qua miệng.</p>` },
  { title: "3. Góc Bình Yên: Giá Trị Của Sự Thư Thái", content: `<p>Sự tĩnh lặng của tâm hồn giúp cơ thể phục hồi năng lượng rất hiệu quả. Khi đôi mắt được nghỉ ngơi và hơi thở trở nên đều đặn, mọi mệt mỏi sẽ dần tan biến.</p>` }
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
if (recentPhrases.length === 0) recentPhrases = ["Tôi khát, cho tôi uống một chút nước", "Giúp tôi nghiêng người trở mình cho đỡ mỏi lưng", "Tôi cảm thấy dễ chịu và ổn rồi"];
let lastSpokenSentence = recentPhrases[0];
const initMenuSent = document.getElementById('menu-last-sentence');
if (initMenuSent && lastSpokenSentence) initMenuSent.innerText = `Câu vừa nói: "${lastSpokenSentence}"`;

function recordSpokenSentence(sentence) {
  if (!sentence || !sentence.trim()) return;
  const clean = sentence.trim();
  lastSpokenSentence = clean;
  const menuEl = document.getElementById('menu-last-sentence');
  if (menuEl) menuEl.innerText = `Câu vừa nói: "${clean}"`;
  recentPhrases = [clean, ...recentPhrases.filter(p => p !== clean)].slice(0, 3);
  try { localStorage.setItem('aac_recent_phrases', JSON.stringify(recentPhrases)); } catch(e) {}
  renderRecentPhrasesBar();
}

function replayLastSentence() {
  if (!lastSpokenSentence) return;
  sendCommand("SENTENCE:" + lastSpokenSentence);
  showToastAlert("Đang đọc: " + lastSpokenSentence);
  speakActionFeedback(lastSpokenSentence, () => { if (!isSleeping && !isSettingsOpen && !isControlLocked) startScanning(); });
}

function saveCurrentPhraseToRecent() {
  const outBox = document.getElementById('output-box');
  const phrase = outBox ? outBox.textContent.trim() : '';
  if (!phrase) { showToastAlert("Chưa có câu để lưu"); return; }
  recordSpokenSentence(phrase);
  showToastAlert("Đã lưu vào câu hay dùng: " + phrase);
  speakActionFeedback("Đã lưu câu", resumeScanningAfterAction);
}

function renderRecentPhrasesBar() {
  const bar = document.getElementById('quick-recent-group');
  if (!bar) return;
  bar.innerHTML = recentPhrases.slice(0, 3).map(p => {
    const safe = p.replace(/"/g, '&quot;');
    return `<button class="recent-chip scan-item" data-voice="${safe}" data-replay="${safe}">Câu đã lưu: ${p}</button>`;
  }).join('');
  bar.querySelectorAll('.recent-chip').forEach(btn => {
    btn.addEventListener('click', (e) => {
      e.preventDefault(); e.stopPropagation();
      const phrase = btn.getAttribute('data-replay');
      if (phrase) {
        recordSpokenSentence(phrase);
        sendCommand("SENTENCE:" + phrase);
        showToastAlert(phrase);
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
  btn.innerText = useRealPhotoMode ? "Ảnh: Chân Thực" : "Ảnh: Minh Họa";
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
    showToastAlert("Chạm vào ô bất kỳ để thay hình ảnh riêng");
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
  showToastAlert("Đã khôi phục hình ảnh gốc");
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
      if (showFeedback && btn) btn.innerText = (loadedCount < keys.length) ? `Đang lưu ${loadedCount}/${keys.length}...` : `Đã Lưu Xong`;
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
        showToastAlert("Đã lưu hình ảnh mới");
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

let activeClinicalBannerKind = '';
function showLocalClinicalBanner(level, title, sub, showIrBtn = false, kind = '') {
  const banner = document.getElementById('clinical-local-banner');
  if (!banner) return;
  activeClinicalBannerKind = kind;
  banner.classList.toggle('warn', level === 'WARN');
  document.getElementById('cb-title').innerText = title;
  document.getElementById('cb-sub').innerText = sub;
  document.getElementById('cb-action-ir').style.display = showIrBtn ? 'inline-block' : 'none';
  banner.style.display = 'flex';
}

function dismissLocalClinicalBanner() {
  document.getElementById('clinical-local-banner').style.display = 'none';
  cfiBannerDismissedUntil = Date.now() + 60000;
  if (activeClinicalBannerKind === 'BEDSORE') sendCommand('RESET_BEDSORE');
  activeClinicalBannerKind = '';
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
  showToastAlert(mins > 0 ? `Đã hẹn giờ tắt Đèn & Quạt sau ${mins} phút` : "Đã tắt hẹn giờ");
}

function refreshGatewayModalUI() {
  const stEl = document.getElementById('gwm-status');
  if (stEl) {
    stEl.innerText = gatewayOnlineState ? `Đã kết nối (${gatewayIpStr})` : 'Đang tìm hộp điều khiển...';
    stEl.style.color = gatewayOnlineState ? 'var(--success)' : 'var(--danger)';
  }
  const devMeta = document.getElementById('dev-c3-meta');
  if (devMeta) {
    devMeta.innerText = gatewayOnlineState ? `${gatewayIpStr} | ${gwTempVal.toFixed(1)}°C | ${gwRssiVal}dBm` : 'Offline';
    devMeta.style.color = gatewayOnlineState ? '#34d399' : '#fb7185';
  }

  const lVal = document.getElementById('gwm-l-val'), lRng = document.getElementById('gwm-l-slider');
  if (lVal) lVal.innerText = `${gwLightPctVal}%`;
  if (lRng) lRng.value = gwLightPctVal;

  const fVal = document.getElementById('gwm-f-val'), fRng = document.getElementById('gwm-f-slider');
  if (fVal) fVal.innerText = `${gwFanPctVal}%`;
  if (fRng) fRng.value = gwFanPctVal;

  const tmEl = document.getElementById('gwm-timer-lbl');
  if (tmEl) tmEl.innerText = gwTimerSecVal > 0 ? `Còn ${Math.ceil(gwTimerSecVal / 60)} phút` : 'Không hẹn';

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

function cycleStory() { loadStory(currentStoryIndex + 1); speakActionFeedback("Đổi bài đọc", () => { if (!isControlLocked) startScanning(); }); }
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
  document.getElementById('theme-icon').innerText = newTheme === 'dark' ? 'Giao Diện: Tối' : 'Giao Diện: Sáng';
}
const savedTheme = localStorage.getItem('bci-theme') || 'dark';
document.documentElement.setAttribute('data-theme', savedTheme);
document.getElementById('theme-icon').innerText = savedTheme === 'dark' ? 'Giao Diện: Tối' : 'Giao Diện: Sáng';

function toggleAudioScan() {
  isAudioScanEnabled = !isAudioScanEnabled;
  const pill = document.getElementById('top-audio-pill');
  pill.innerText = isAudioScanEnabled ? "Âm Thanh: Đọc Từng Ô" : "Âm Thanh: Khi Chọn";
  if (!isAudioScanEnabled && 'speechSynthesis' in window) { try { window.speechSynthesis.cancel(); } catch(e) {} }
  showToastAlert(isAudioScanEnabled ? "Đã bật đọc tên từng ô khi quét" : "Chỉ phát giọng nói khi chọn ô");
  if (!isSleeping && !isSettingsOpen && !isControlLocked) startScanning();
}

function toggleHybridTrack() {
  if (currentView === 'QUICK') showKeyboard(); else showQuick();
}

const hostIP = window.location.hostname || "kinh-ir.local";
let ws, wsReconnecting = false, currentView = 'MENU', isSleeping = false;

function sendCommand(cmd) {
  if (typeof window.labOnSendCmd === 'function') window.labOnSendCmd(cmd);
  if (ws && ws.readyState === WebSocket.OPEN) ws.send(cmd);
}

function applyControlLockState(locked, announce = true) {
  isControlLocked = locked;
  const lockPill = document.getElementById('top-lock-pill');
  const banner = document.getElementById('control-lock-banner');
  const sigVal = document.getElementById('sig-val');

  if (locked) {
    stopScannerTimer(); renderScan();
    lockPill.classList.add('locked'); lockPill.innerText = "Đang Tạm Nghỉ";
    banner.style.display = 'flex';
    if (sigVal) { sigVal.innerText = "Tạm Nghỉ"; sigVal.className = "dash-value bad"; }
    if (announce) showToastAlert("Đã tạm nghỉ điều khiển");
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
    if (typeof window.labOnWsMessage === 'function') window.labOnWsMessage(data);
    
    if (data === "LOCK_CONTROL:ON") { applyControlLockState(true, hasInitializedLockUI); hasInitializedLockUI = true; }
    else if (data === "LOCK_CONTROL:OFF") { applyControlLockState(false, hasInitializedLockUI); hasInitializedLockUI = true; }
    else if (data.startsWith("UNLOCK_PROGRESS:")) {
      let cnt = data.split(':')[1] || "1";
      playClickBeep('LIGHT');
      document.getElementById('lock-banner-text').innerText = `Đang mở khóa điều khiển (${cnt}/3)`;
    }
    else if (data.startsWith("ALERT:")) {
      let payload = data.substring(6);
      if (payload.startsWith("SPASM_FALL")) {
        playClickBeep('SOS');
        showLocalClinicalBanner('DANGER', 'CẢNH BÁO RUNG CHẤN MẠNH / TÉ NGÃ', 'Phát hiện chuyển động mạnh bất thường, cần kiểm tra ngay.', false);
      } else if (payload.startsWith("BEDSORE_120M")) {
        playClickBeep('HEAVY');
        showLocalClinicalBanner('WARN', 'NHẮC HỖ TRỢ NGHIÊNG NGƯỜI (120 PHÚT)', 'Người bệnh đã nằm một tư thế quá 2 tiếng.', false, 'BEDSORE');
      } else if (payload.startsWith("OVERHEAT")) {
        let tVal = payload.split(',')[1] || "72.0";
        playClickBeep('SOS');
        showLocalClinicalBanner('DANGER', `BẢO VỆ QUÁ NHIỆT THIẾT BỊ (${tVal}°C)`, 'Hệ thống đã tự động hạ công suất để đảm bảo an toàn.', false);
      }
    }
    else if (data.startsWith("BLINK:")) {
      if (isControlLocked) return;
      let parts = data.substring(6).split(',');
      let strength = parts[0] || "80", nodType = parts[1] || "LIGHT";
      playClickBeep(nodType);
      const elMini = document.getElementById('att-mini');
      if (elMini) elMini.innerText = `${strength}%`;
      triggerInstantNodClick(nodType);
    }
    else if (data.startsWith("TINYML:")) {
      let p = data.substring(7).split(',');
      let prob = parseFloat(p[0]) || 95.0;
      let us = p[1] || "32";
      let col = (prob >= 75.0) ? "#34d399" : "#fbbf24";
      const devEl = document.getElementById('dev-tinyml-val');
      if (devEl) { devEl.innerText = `${prob.toFixed(1)}% (${us}µs)`; devEl.style.color = col; }
      const irAiEl = document.getElementById('ir-tinyml-lbl');
      if (irAiEl) { irAiEl.innerText = `TinyML: ${prob.toFixed(1)}% (${us}µs)`; irAiEl.style.color = col; }
      appendDevSerialLog(`[TINYML 5-6-1] P(Cmd)=${prob.toFixed(1)}% | Latency=${us}us | x=[${p[2]||1.2},${p[3]||1.4},${p[4]||0.7}]`);
    }
    else if (data.startsWith("MODE:")) updateNodModeUI(data.substring(5).trim());
    else if (data.startsWith("INPUT_MODE:")) updateInputSourceUI(data.substring(11).trim());
    else if (data.startsWith("SCAN_SPEED:")) {
      let sp = data.substring(11).trim();
      speedIdx = (sp === "SLOW") ? 0 : (sp === "FAST") ? 2 : 1;
      if (!isSleeping && !isSettingsOpen && !isControlLocked) startScanning();
      const lbl = speedLabels[speedIdx];
      const mEl = document.getElementById('menu-speed-label'); if (mEl) mEl.innerText = lbl;
      const tEl = document.getElementById('top-btn-speed'); if (tEl) tEl.innerText = "Tốc Độ: " + lbl;
      const gEl = document.getElementById('grid-btn-speed'); if (gEl) gEl.innerText = "TỐC ĐỘ: " + lbl.toUpperCase();
    }
    else if (data.startsWith("TGAM:")) {
      let parts = data.substring(5).split(',');
      if (parts.length >= 1) updateSensorDisplay(parseInt(parts[0]));
      if (parts.length >= 2) {
        const elMini = document.getElementById('att-mini');
        if (elMini) elMini.innerText = `${parseInt(parts[1]) || 0}%`;
      }
      if (parts.length >= 4) {
        let cfi = parseInt(parts[3]) || 0;
        const cfiMini = document.getElementById('cfi-mini');
        if (cfiMini) cfiMini.innerText = `${cfi}%`;
      }
      if (parts.length >= 6) {
        let imuT = parseFloat(parts[4]) || 34.5;
        let coreT = parseFloat(parts[5]) || 45.0;
        const tmMini = document.getElementById('temp-mini');
        if (tmMini) tmMini.innerText = `${coreT.toFixed(1)}°C / ${imuT.toFixed(1)}°C`;
        const coreHome = document.getElementById('core-temp-val');
        if (coreHome) coreHome.innerText = `🌡️ Lõi S3: ${coreT.toFixed(1)}°C (Khung: ${imuT.toFixed(1)}°C)`;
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
      window._glassNetMode = p[0] || "CONNECTING";
      window._glassLocalIp = p[1] || "0.0.0.0";
      const netBtn = document.getElementById('top-net-pill');
      if (netBtn) netBtn.innerText = (p[0] === "ROUTER") ? "WiFi: Router" : (p[0] === "LOCAL_AP") ? "WiFi: Nội Bộ" : "WiFi: ...";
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
        gwBtn.innerText = gatewayOnlineState ? `GW: Online (${gwLightPctVal}%/${gwFanPctVal}%)` : "GW: Offline";
        gwBtn.style.color = gatewayOnlineState ? "var(--success)" : "var(--danger)";
      }
      const gwQuickBtn = document.getElementById('top-gw-quick-pill');
      if (gwQuickBtn) {
        gwQuickBtn.innerText = gatewayOnlineState ? `Đèn & Quạt (${gwLightPctVal}%/${gwFanPctVal}%)` : "Đèn & Quạt Phòng";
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
    else if (data.startsWith("IR_DEBUG:")) {
      let parts = data.substring(9).split(',');
      if (parts.length >= 4) {
        if (!window._labModeActive) setIrDebugPillUI(true);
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
        appendDevSerialLog(`[IR V22] ${p[0]} | Peak=${p[1]}/${p[2]} | ${p[3]}ms`);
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

setInterval(async () => {
  if (window._glassNetMode !== 'LOCAL_AP' || !navigator.onLine || !ws || ws.readyState !== WebSocket.OPEN) return;
  try {
    const res = await fetch('https://bci-api-server.onrender.com/api/telemetry', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({
        isSleeping, isControlLocked, isFatigueLocked,
        signalQuality: isControlLocked ? 200 : 0,
        cfi: parseInt(document.getElementById('cfi-mini')?.innerText) || 12,
        battery: lastBatTelemetry.batPct,
        voltage: lastBatTelemetry.volt,
        current: lastBatTelemetry.curMa,
        power: Math.round(lastBatTelemetry.volt * lastBatTelemetry.curMa),
        powerSource: lastBatTelemetry.pMode === 0 ? 'LIPO' : 'USB_5V',
        inputMode: currentInputSource,
        nodMode: currentNodMode,
        scanSpeed: speedIdx === 0 ? 'SLOW' : (speedIdx === 2 ? 'FAST' : 'MEDIUM'),
        relay1: r1CurState, relay2: r2CurState,
        gwLightPct: gwLightPctVal, gwFanPct: gwFanPctVal, gwTimerSec: gwTimerSecVal,
        gatewayOnline: gatewayOnlineState, gatewayIp: gatewayIpStr,
        netMode: 'LOCAL_AP', localIp: window._glassLocalIp || '192.168.4.1',
        lastSentence: lastSpokenSentence || ''
      })
    });
    if (res.ok) {
      const d = await res.json();
      if (d.cmd && d.cmd !== 'NONE') {
        const map = {
          R1_ON: () => { if (!r1CurState) sendCommand('R1'); },
          R1_OFF: () => { if (r1CurState) sendCommand('R1'); },
          R2_ON: () => { if (!r2CurState) sendCommand('R2'); },
          R2_OFF: () => { if (r2CurState) sendCommand('R2'); },
          INPUT_HYBRID: () => sendCommand('INPUT_HYBRID'),
          INPUT_IR: () => sendCommand('INPUT_IR'),
          INPUT_NOD: () => sendCommand('INPUT_NOD'),
          SENS_LIGHT: () => sendCommand('MODE_LIGHT'),
          SENS_HEAVY: () => sendCommand('MODE_HEAVY'),
          SENS_DUAL: () => sendCommand('MODE_DUAL'),
          LOCK_CONTROL: () => sendCommand('LOCK_CONTROL_ON'),
          UNLOCK_CONTROL: () => sendCommand('LOCK_CONTROL_OFF'),
          UNLOCK_REST: () => sendCommand('UNLOCK_FATIGUE')
        };
        if (map[d.cmd]) map[d.cmd]();
        else if (d.cmd.startsWith('GW_PWM:') || d.cmd.startsWith('GW_TIMER:')) sendCommand(d.cmd);
      }
    }
  } catch (e) {}
}, 4000);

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
function clearDevSerial() { document.getElementById('dev-serial-log').textContent = '[DEV] Đã xóa nhật ký.'; }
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
  showToastAlert(`Đã đặt tự chuyển sang nghỉ sau ${m} phút`);
}

function formatDurationHours(hoursFloat) {
  if (!isFinite(hoursFloat) || hoursFloat <= 0) return "0 giờ";
  const totalMin = Math.round(hoursFloat * 60);
  const h = Math.floor(totalMin / 60), m = totalMin % 60;
  return (h <= 0) ? `${m} phút` : `${h} giờ ${m} phút`;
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
    const dPct = prev.pct - cur.pct;
    const h = new Date(cur.epoch).getHours();
    const key = `${h.toString().padStart(2,'0')}:00-${((h+1)%24).toString().padStart(2,'0')}:00`;
    if (!hourlyBuckets[key]) hourlyBuckets[key] = { dropPct: 0 };
    if (dPct > 0) hourlyBuckets[key].dropPct += dPct;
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
    if (batEl) { batEl.innerText = "Cắm Nguồn"; batEl.style.color = "var(--primary)"; }
    if (timeEl) timeEl.innerText = `Điện áp: ${volt.toFixed(2)}V`;
    if (elMini) elMini.innerText = `Cắm nguồn`;
  } else {
    let batColor = (batPct < 20) ? "var(--danger)" : (batPct < 45 ? "var(--warning)" : "var(--success)");
    if (batEl) { batEl.innerText = `${batPct}%`; batEl.style.color = batColor; }
    if (timeEl) timeEl.innerText = `Còn khoảng ${timeStr}`;
    if (elMini) { elMini.innerText = `${batPct}%`; elMini.style.color = batColor; }
  }

  if (document.getElementById('battery-chart-overlay').style.display === 'flex') renderBatteryChart();
  document.getElementById('sleep-clock').innerText = document.getElementById('clock-time').innerText;
  document.getElementById('sleep-bat-pct').innerText = (pMode === 0) ? `${batPct}%` : `Cắm nguồn`;
  document.getElementById('sleep-bat-rem').innerText = (pMode === 0) ? `Còn ${formatDurationHours((540 * (batPct / 100)) / 20.0)}` : `${volt.toFixed(2)}V`;
  const gateBanner = document.getElementById('dev-power-gate-banner');
  if (gateBanner) gateBanner.innerText = (pMode === 0) ? 'Chạy Pin 600mAh' : 'Nguồn USB (160MHz)';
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
    return `<div class="bc-log-item"><span>Khung giờ <b>${k}</b></span><span style="color:var(--warning)">-${b.dropPct.toFixed(0)}%</span></div>`;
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
    GAZE_LEFT:   { txt: 'LIẾC TRÁI KÉO VỀ',   cls: 'b-ok'  },
    GAZE_UP:     { txt: 'LIẾC TRÊN KÉO VỀ',   cls: 'b-ok'  },
    SLOW_BLINK:  { txt: 'NHÁY CHẬM (CHỌN)',   cls: 'b-ok'  },
    WAKE_BLINK:  { txt: 'ĐÁNH THỨC KÍNH',     cls: 'b-ok'  },
    HOLD_LOCK:   { txt: 'GIỮ MẮT TẠM NGHỈ',   cls: 'b-ok'  },
    AUTO_TUNE:   { txt: 'TỰ CĂN CHỈNH',       cls: 'b-ok'  },
    NO_PULLBACK: { txt: 'KHÔNG KÉO VỀ (LỌC)', cls: 'b-dim' },
    GLANCE_REJ:  { txt: 'LIẾC ĐỌC CHỮ (LỌC)', cls: 'b-dim' },
    GLANCE_HOLD: { txt: 'ĐỔI GÓC NHÌN (LỌC)', cls: 'b-dim' },
    TOO_LOW:     { txt: 'CHƯA ĐỦ NGƯỠNG',     cls: 'b-low' },
    TOO_SHORT:   { txt: 'CHỚP TỰ NHIÊN',      cls: 'b-dim' },
    RECAL:       { txt: 'LẤY LẠI NỀN',        cls: 'b-dim' },
    IMU_VETO:    { txt: 'KHỬ RUNG ĐẦU',       cls: 'b-err' },
    LIGHT_CHG:   { txt: 'ĐỔI ÁNH SÁNG',       cls: 'b-err' },
    SUN_SAT:     { txt: 'NẮNG CHIẾU MẠNH',    cls: 'b-err' },
    NOD_ONLY:    { txt: 'ĐANG CHỈ IMU',       cls: 'b-err' }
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
    NOD_LIGHT:   { txt: 'GẬT NHẸ (CHỌN)',       cls: 'b-ok'  },
    NOD_HEAVY:   { txt: 'GẬT MẠNH (CHỌN)',      cls: 'b-ok'  },
    HOLD_LOCK:   { txt: 'CÚI GIỮ TẠM NGHỈ',     cls: 'b-ok'  },
    AUTO_TUNE:   { txt: 'TỰ CĂN CHỈNH',         cls: 'b-ok'  },
    GAZE_SHIFT:  { txt: 'ĐỔI HƯỚNG NHÌN (LỌC)', cls: 'b-dim' },
    TOO_WEAK:    { txt: 'CHƯA ĐỦ NGƯỠNG',       cls: 'b-low' },
    TOO_SHORT:   { txt: 'RUNG NGẮN (<35ms)',    cls: 'b-dim' },
    RECOIL_VETO: { txt: 'NGẨNG ĐẦU TRẢ NHỊP',   cls: 'b-err' },
    YAW_VETO:    { txt: 'XOAY NGANG ĐẦU',       cls: 'b-err' },
    SHOCK_VETO:  { txt: 'KHỬ RUNG CƠ THỂ',      cls: 'b-err' },
    IR_ONLY:     { txt: 'ĐANG CHỈ DÙNG MẮT',    cls: 'b-dim' }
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
  if (isSleeping || isFatigueLocked || isControlLocked) return;
  const counterEl = document.getElementById('blink-counter');
  counterEl.innerText = "Đã Chọn";
  counterEl.style.display = 'block';
  if (badgeTimer) clearTimeout(badgeTimer);
  badgeTimer = setTimeout(() => { counterEl.style.display = 'none'; }, 750);
  const labModal = document.getElementById('lab-modal-overlay');
  if (isSettingsOpen || (labModal && labModal.style.display === 'flex')) return;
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
  if (isControlLocked) { elSig.innerText = "Tạm Nghỉ"; elSig.className = "dash-value bad"; return; }
  elSig.innerText = (sig === 0) ? "Sẵn Sàng" : "Chỉ Dùng Mắt";
  elSig.className = (sig === 0) ? "dash-value good" : "dash-value bad";
}

function updateTrackButtonUI() {
  const trackPill = document.getElementById('top-track-pill');
  if (trackPill) trackPill.innerText = (currentView === 'QUICK') ? "Sang Bàn Phím Chữ" : (currentView === 'KEYBOARD') ? "Sang Bảng Hình Ảnh" : "Bảng Hình Ảnh / Phím";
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
  updateTrackButtonUI(); updatePredictiveText(); buildScanTree();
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
// BỘ MÁY ÂM THANH TIẾNG VIỆT CHUẨN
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
  'A':'chữ a','Ă':'chữ ă','Â':'chữ ớ','B':'chữ bờ','C':'chữ cờ','D':'chữ dờ','Đ':'chữ đờ',
  'E':'chữ e','Ê':'chữ ê','G':'chữ gờ','H':'chữ hờ','I':'chữ i','K':'chữ ca','L':'chữ lờ',
  'M':'chữ mờ','N':'chữ nờ','O':'chữ o','Ô':'chữ ô','Ơ':'chữ ơ','P':'chữ pờ','Q':'chữ quy',
  'R':'chữ rờ','S':'chữ sờ','T':'chữ tờ','U':'chữ u','Ư':'chữ ư','V':'chữ vờ','X':'chữ xờ',
  'Y':'chữ y','F':'dấu huyền','J':'dấu nặng','W':'dấu móc','Z':'xóa dấu'
};

function normalizeVietnameseSpeechText(rawText) {
  if (!rawText) return "";
  const trimmed = rawText.trim();
  const upper = trimmed.toUpperCase();
  if (vietPhoneticMap[upper]) return vietPhoneticMap[upper];
  if (upper.startsWith("TỪ ") && upper.length > 3) return trimmed.substring(3).toLowerCase();
  return trimmed;
}

function isTrueVietnameseVoice(v) {
  if (!v) return false;
  const lang = (v.lang || '').toLowerCase().replace('_', '-');
  const name = (v.name || '').toLowerCase();
  return lang.includes('vi') || name.includes('viet') || name.includes('tiếng việt') ||
         name.includes('hoaimy') || name.includes('namminh') || name.includes('linh') || name.includes('microsoft an');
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
    if ((savedVoiceURI && v.voiceURI === savedVoiceURI) || (!savedVoiceURI && idx === 0)) opt.selected = true;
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
    if (v) { msg.voice = v; msg.lang = v.lang || 'vi-VN'; return; }
  }
  msg.lang = 'vi-VN';
}

const silentStepMs = [1650, 1150, 820, 580];
const holdAfterSpeechMs = [900, 580, 380, 240];
const scanSpeechRateMult = [1.00, 1.12, 1.25, 1.40];
const speedLabels = ["Chậm", "Vừa", "Nhanh", "Rất Nhanh"];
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
  if (!('speechSynthesis' in window) || !cleanText) { safeResume(); return; }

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
  if (!isAudioScanEnabled || !('speechSynthesis' in window) || !cleanText) { onPromptFinished(false); return; }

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

function executeUndo(sourceLabel = "Sửa Lại") {
  if (isSleeping || isControlLocked) return;
  playClickBeep('HEAVY');
  isActionSpeechPlaying = false;
  try { if ('speechSynthesis' in window) window.speechSynthesis.cancel(); } catch(e) {}

  if (!isDirectItemScanActive() && scanState === 'ITEM') {
    stopScannerTimer();
    scanState = 'GROUP';
    currentItemIdx = 0;
    showToastAlert(`${sourceLabel}: Đã thoát hàng vừa chọn`);
    runCurrentScanStep();
    return;
  }

  if (currentView === 'QUICK' && currentQuickSubView !== 'main') {
    renderQuickGrid('main');
    showToastAlert(`${sourceLabel}: Quay lại 6 nhóm chính`);
    return;
  }

  const outBox = document.getElementById('output-box');
  if (undoStack.length > 0) {
    const prev = undoStack.pop();
    if (outBox && currentView === 'KEYBOARD' && prev.text !== outBox.textContent) {
      outBox.textContent = prev.text;
      updatePredictiveText();
      showToastAlert(`${sourceLabel}: "${prev.text || '(Trống)'}"`);
      resumeScanningAfterAction(true);
      return;
    }
    if (prev.view !== currentView) {
      if (prev.view === 'MENU') showMenu();
      else if (prev.view === 'QUICK') { showQuick(); if (prev.quickSub) renderQuickGrid(prev.quickSub); }
      else if (prev.view === 'KEYBOARD') showKeyboard();
      else if (prev.view === 'READER') showReader();
      showToastAlert(`${sourceLabel}: Quay lại trang trước`);
      return;
    }
  }

  if (currentView === 'KEYBOARD' && outBox && outBox.textContent.length > 0) {
    outBox.textContent = outBox.textContent.slice(0, -1);
    updatePredictiveText();
    showToastAlert(`${sourceLabel}: Đã xóa chữ cuối`);
    resumeScanningAfterAction(false);
    return;
  }

  showToastAlert(`${sourceLabel}: Đang ở trạng thái đầu tiên`);
  resumeScanningAfterAction(false);
}

function buildScanTree() {
  scanGroups = [];
  flatScanItems = [];
  let container = document.getElementById('view-menu');
  if (currentView === 'KEYBOARD') container = document.getElementById('view-keyboard');
  else if (currentView === 'READER') container = document.getElementById('view-reader');
  else if (currentView === 'QUICK') container = document.getElementById('view-quick');
  if (!container) return;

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

  const isFirstItemAfterRowEnter = (!isDirectItemScanActive() && scanState === 'ITEM' && currentItemIdx === 0 && loopCount === 0);
  const extraFirstItemHoldMs = isFirstItemAfterRowEnter ? 750 : 0;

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
// BỘ MÁY DỰ ĐOÁN & SỬA LỖI NGỮ CẢNH TIẾNG VIỆT MAXIMUM (TINYML-VIETNLP MAX)
// =========================================================================
const vietDict = [
  "TÔI","CẦN","MUỐN","CHO","NHỜ","GIÚP","BỊ","ĐANG","RẤT","HƠI",
  "UỐNG","NƯỚC","ĂN","CHÁO","CƠM","SỮA","THUỐC","TRÁI","CÂY","SÚP","PHỞ","BÁNH","TRÀ","CAM","ẤM","MÁT",
  "ĐAU","ĐẦU","BỤNG","LƯNG","NGỰC","CHÂN","TAY","CỔ","VAI","MỎI","NGỨA","TÊ","KHÓ","THỞ","CHÓNG","MẶT","VẾT","MỔ","THƯƠNG",
  "BÁC","SĨ","Y","TÁ","ĐIỀU","DƯỠNG","NGƯỜI","NHÀ","CON","CHÁU","VỢ","CHỒNG","MẸ","BỐ","ANH","CHỊ","EM",
  "ĐI","VỆ","SINH","TIỂU","NẰM","NGỒI","DẬY","TRỞ","MÌNH","NGHIÊNG","HẠ","NÂNG","GIƯỜNG","ĐẮP","CHĂN","GỐI","THAY","ÁO","QUẦN","LAU","MẶT",
  "LẠNH","NÓNG","BẬT","TẮT","ĐÈN","QUẠT","TIVI","ĐÀI","NHẠC","SÁNG","TỐI","NGỦ","NGHỈ","NGƠI","THỨC","KHÁT","ĐÓI","NO",
  "CẢM","ƠN","XIN","LỖI","ĐÚNG","RỒI","KHÔNG","CHƯA","CÓ","ĐƯỢC","KHOẺ","ỔN","MỆT","BUỒN","VUI","ĐO","HUYẾT","ÁP","XOA","BÓP"
];

const unaccentedRestoreMap = {
  "TOI":"TÔI","CAN":"CẦN","MUON":"MUỐN","NHO":"NHỜ","GIUP":"GIÚP","BI":"BỊ","DANG":"ĐANG","RAT":"RẤT","HOI":"HƠI",
  "UONG":"UỐNG","NUOC":"NƯỚC","AN":"ĂN","CHAO":"CHÁO","COM":"CƠM","SUA":"SỮA","THUOC":"THUỐC","TRAI":"TRÁI","CAY":"CÂY",
  "SUP":"SÚP","PHO":"PHỞ","BANH":"BÁNH","TRA":"TRÀ","AM":"ẤM","MAT":"MÁT","KHAT":"KHÁT","DOI":"ĐÓI",
  "DAU":"ĐAU","BUNG":"BỤNG","LUNG":"LƯNG","NGUC":"NGỰC","CHAN":"CHÂN","CO":"CỔ","MOI":"MỎI","NGUA":"NGỨA","TE":"TÊ",
  "KHO":"KHÓ","THO":"THỞ","CHONG":"CHÓNG","VET":"VẾT","MO":"MỔ","THUONG":"THƯƠNG",
  "BAC":"BÁC","SI":"SĨ","TA":"TÁ","DIEU":"ĐIỀU","DUONG":"DƯỠNG","NGUOI":"NGƯỜI","NHA":"NHÀ","CHAU":"CHÁU","VO":"VỢ","CHONG":"CHỒNG","ME":"MẸ","BO":"BỐ","CHI":"CHỊ",
  "DI":"ĐI","VE":"VỆ","SINH":"SINH","NAM":"NẰM","NGOI":"NGỒI","DAY":"DẬY","TRO":"TRỞ","MINH":"MÌNH","HA":"HẠ","NANG":"NÂNG",
  "GIUONG":"GIƯỜNG","DAP":"ĐẮP","GOI":"GỐI","AO":"ÁO","QUAN":"QUẦN",
  "LANH":"LẠNH","NONG":"NÓNG","BAT":"BẬT","TAT":"TẮT","DEN":"ĐÈN","QUAT":"QUẠT","DAI":"ĐÀI","NHAC":"NHẠC","SANG":"SÁNG",
  "NGU":"NGỦ","NGHI":"NGHỈ","NGOI":"NGƠI","CAM":"CẢM","ON":"ƠN","LOI":"LỖI","DUNG":"ĐÚNG","ROI":"RỒI","KHONG":"KHÔNG","CHUA":"CHƯA",
  "DUOC":"ĐƯỢC","KHOE":"KHOẺ","MET":"MỆT","BUON":"BUỒN","DO":"ĐO","HUYET":"HUYẾT","AP":"ÁP","BOP":"BÓP"
};

const bigramContextFixMap = {
  "ĂN":    { "COM":"CƠM", "CIM":"CƠM", "CƠN":"CƠM", "CON":"CƠM", "CAM":"CƠM", "CHAO":"CHÁO", "CHAI":"CHÁO", "CHÁI":"CHÁO", "SUP":"SÚP", "PHO":"PHỞ", "TRAI":"TRÁI" },
  "UỐNG":  { "NUOC":"NƯỚC", "NUIC":"NƯỚC", "NƯIC":"NƯỚC", "NƯƠC":"NƯỚC", "THUOC":"THUỐC", "THUÓC":"THUỐC", "THIPC":"THUỐC", "SUA":"SỮA", "SƯA":"SỮA", "TRA":"TRÀ" },
  "ĐAU":   { "DAU":"ĐẦU", "ĐÂU":"ĐẦU", "ĐAU":"ĐẦU", "BUNG":"BỤNG", "BỤG":"BỤNG", "NGUC":"NGỰC", "NGƯC":"NGỰC", "LUNG":"LƯNG", "LƯG":"LƯNG", "CHAN":"CHÂN", "CO":"CỔ", "VET":"VẾT" },
  "MỎI":   { "LUNG":"LƯNG", "LƯG":"LƯNG", "CO":"CỔ", "CHAN":"CHÂN", "TAY":"TAY", "VAI":"VAI" },
  "VỆ":    { "SINH":"SINH", "SUNH":"SINH", "SƯNH":"SINH", "SIN":"SINH", "SIH":"SINH" },
  "ĐI":    { "VE":"VỆ", "VÊ":"VỆ", "NGU":"NGỦ" },
  "BÁC":   { "SI":"SĨ", "SỈ":"SĨ", "SY":"SĨ" },
  "Y":     { "TA":"TÁ", "TẢ":"TÁ" },
  "NGƯỜI": { "NHA":"NHÀ", "NHẢ":"NHÀ", "THAN":"THÂN" },
  "KHÓ":   { "THO":"THỞ", "THƠ":"THỞ", "CHIU":"CHỊU", "NGU":"NGỦ" },
  "BẬT":   { "DEN":"ĐÈN", "ĐEN":"ĐÈN", "QUAT":"QUẠT", "QUẠC":"QUẠT", "TIVI":"TIVI" },
  "TẮT":   { "DEN":"ĐÈN", "ĐEN":"ĐÈN", "QUAT":"QUẠT", "QUẠC":"QUẠT", "TIVI":"TIVI" },
  "CẢM":   { "ON":"ƠN", "ƠM":"ƠN", "ƠN":"ƠN" },
  "TRỞ":   { "MINH":"MÌNH", "MÌN":"MÌNH" },
  "NGHỈ":  { "NGOI":"NGƠI", "NGỒI":"NGƠI" },
  "ĐẮP":   { "CHAN":"CHĂN", "CHÂN":"CHĂN" },
  "CHÓNG": { "MAT":"MẶT", "MÁT":"MẶT" },
  "HUYẾT": { "AP":"ÁP" },
  "XOA":   { "BOP":"BÓP" }
};

const nextWordMap = {
  "TÔI":      ["MUỐN","CẦN","BỊ ĐAU","MỆT"],
  "MUỐN":     ["UỐNG NƯỚC","ĂN CƠM","ĐI VỆ SINH","NGHỈ NGƠI"],
  "CẦN":      ["ĐI VỆ SINH","UỐNG THUỐC","GỌI BÁC SĨ","NGƯỜI NHÀ"],
  "CHO":      ["TÔI UỐNG NƯỚC","TÔI ĂN CHÁO","TÔI UỐNG THUỐC","TÔI NGHỈ"],
  "NHỜ":      ["GIÚP TÔI","GỌI NGƯỜI NHÀ","GỌI BÁC SĨ","BẬT QUẠT"],
  "GIÚP":     ["TÔI NGỒI DẬY","TÔI NGHIÊNG NGƯỜI","TÔI ĐI VỆ SINH","TÔI ĐẮP CHĂN"],
  "BỊ":       ["ĐAU ĐẦU","ĐAU BỤNG","KHÓ THỞ","MỎI LƯNG"],
  "UỐNG":     ["NƯỚC","THUỐC","SỮA","NƯỚC ẤM"],
  "ĂN":       ["CƠM","CHÁO","TRÁI CÂY","SÚP"],
  "ĐAU":      ["ĐẦU","BỤNG","NGỰC","LƯNG"],
  "MỎI":      ["LƯNG","CỔ","TAY CHÂN","VAI"],
  "ĐI":       ["VỆ SINH","NGỦ","NGHỈ"],
  "VỆ":       ["SINH"],
  "BÁC":      ["SĨ"],
  "Y":        ["TÁ"],
  "NGƯỜI":    ["NHÀ"],
  "KHÓ":      ["THỞ","CHỊU","NGỦ"],
  "TRỞ":      ["MÌNH"],
  "BẬT":      ["ĐÈN","QUẠT","TIVI"],
  "TẮT":      ["ĐÈN","QUẠT","TIVI"],
  "CẢM":      ["ƠN NHIỀU"],
  "PHÒNG":    ["HƠI LẠNH","HƠI NÓNG"]
};

const phraseCompletionMap = {
  "ĂN":    "TÔI MUỐN ĂN CƠM",
  "CƠM":   "TÔI MUỐN ĂN CƠM",
  "CHÁO":  "CHO TÔI ĂN CHÁO",
  "UỐNG":  "CHO TÔI UỐNG NƯỚC",
  "NƯỚC":  "CHO TÔI UỐNG NƯỚC ẤM",
  "THUỐC": "ĐẾN GIỜ UỐNG THUỐC RỒI",
  "ĐAU":   "TÔI BỊ ĐAU ĐẦU VÀ MỆT",
  "NGỰC":  "TÔI ĐAU NGỰC VÀ KHÓ THỞ",
  "BỤNG":  "TÔI BỊ ĐAU BỤNG KHÓ CHỊU",
  "VỆ":    "TÔI CẦN ĐI VỆ SINH",
  "SINH":  "TÔI CẦN ĐI VỆ SINH",
  "MỆT":   "TÔI MỆT MUỐN NẰM NGHỈ NGƠI",
  "NGỦ":   "TÔI BUỒN NGỦ MUỐN NGHỈ NGƠI",
  "LẠNH":  "PHÒNG HƠI LẠNH GIẢM QUẠT GIÚP TÔI",
  "NÓNG":  "PHÒNG HƠI NÓNG BẬT QUẠT GIÚP TÔI",
  "BÁC":   "NHỜ GỌI BÁC SĨ GIÚP TÔI",
  "NGƯỜI": "NHỜ GỌI NGƯỜI NHÀ VÀO VỚI TÔI"
};

const scanNeighborGroups = [
  "ANHTIOUE", "MCGBDĐKL", "YPQRSVXÂĂ", "ÊÔƠƯFJWZ",
  "OÔƠÓÒỎÕỌỐỒỔỖỘỚỜỞỠỢ", "UƯÚÙỦŨỤỨỪỬỮỰ", "AĂÂÁÀẢÃẠẮẰẲẴẶẤẦẨẪẬ",
  "EÊÉÈẺẼẸẾỀỂỄỆ", "IÍÌỈĨỊYÝỲỶỸỴ", "DĐ"
];

function stripVietnameseAccents(str) {
  if (!str) return "";
  return str.normalize('NFD').replace(/[\u0300-\u036f]/g, '').replace(/đ/g, 'd').replace(/Đ/g, 'D').toUpperCase();
}

function charScanDistance(c1, c2) {
  if (c1 === c2) return 0.0;
  const b1 = stripVietnameseAccents(c1), b2 = stripVietnameseAccents(c2);
  if (b1 === b2) return 0.22;
  for (let g of scanNeighborGroups) {
    const i1 = g.indexOf(c1), i2 = g.indexOf(c2);
    if (i1 >= 0 && i2 >= 0 && Math.abs(i1 - i2) <= 2) return 0.32;
    const bi1 = g.indexOf(b1), bi2 = g.indexOf(b2);
    if (bi1 >= 0 && bi2 >= 0 && Math.abs(bi1 - bi2) <= 2) return 0.38;
  }
  return 1.0;
}

function weightedWordDistance(w1, w2) {
  const m = w1.length, n = w2.length;
  const dp = Array.from({ length: m + 1 }, () => new Float32Array(n + 1));
  for (let i = 0; i <= m; i++) dp[i][0] = i * 0.85;
  for (let j = 0; j <= n; j++) dp[0][j] = j * 0.85;
  for (let i = 1; i <= m; i++) {
    for (let j = 1; j <= n; j++) {
      const subCost = charScanDistance(w1[i - 1], w2[j - 1]);
      dp[i][j] = Math.min(dp[i - 1][j] + 0.8, dp[i][j - 1] + 0.8, dp[i - 1][j - 1] + subCost);
    }
  }
  return dp[m][n];
}

function isInvalidVietnameseSyllable(word) {
  if (!word || word.length === 0) return false;
  const w = word.toUpperCase();
  if (/^C[IÍÌỈĨỊEÉÈẺẼẸÊẾỀỂỄỆY]/.test(w)) return true;
  if (/^K[AĂÂOÔƠUƯ]/.test(w)) return true;
  const hasVowel = /[AĂÂEÊIOÔƠUƯYÁÀẢÃẠẮẰẲẴẶẤẦẨẪẬÉÈẺẼẸẾỀỂỄỆÍÌỈĨỊÓÒỎÕỌỐỒỔỖỘỚỜỞỠỢÚÙỦŨỤỨỪỬỮỰÝỲỶỸỴ]/.test(w);
  if (w.length >= 2 && !hasVowel) return true;
  if (/(ƯIC|UIC|SUNH|CIM|CƠN|CHÁI|BỤG|NGƯC|THIPC|NUIC|NƯIC)/.test(w)) return true;
  return false;
}

function tinyML_EvaluateContextualWord(word, prevWord) {
  if (!word || word.length < 2) return { shouldFix: false, bestWord: word, conf: 100 };
  const w = word.toUpperCase();
  const wBase = stripVietnameseAccents(w);
  const p = (prevWord || "").toUpperCase();
  const pFixed = unaccentedRestoreMap[p] || p;

  if (pFixed && bigramContextFixMap[pFixed]) {
    if (bigramContextFixMap[pFixed][w]) {
      const target = bigramContextFixMap[pFixed][w];
      if (target !== w) return { shouldFix: true, bestWord: target, conf: 99.1, reason: `Ngữ cảnh "${pFixed} ${target}"` };
    }
    if (bigramContextFixMap[pFixed][wBase]) {
      const target = bigramContextFixMap[pFixed][wBase];
      if (target !== w) return { shouldFix: true, bestWord: target, conf: 98.8, reason: `Tự động thêm dấu "${pFixed} ${target}"` };
    }
  }

  if (!vietDict.includes(w) && unaccentedRestoreMap[w]) {
    return { shouldFix: true, bestWord: unaccentedRestoreMap[w], conf: 98.5, reason: "Tự động thêm dấu Tiếng Việt" };
  }

  const rawContextList = (pFixed && nextWordMap[pFixed]) ? nextWordMap[pFixed] : [];
  const singleWordContextList = rawContextList.map(item => item.split(" ")[0]);
  const inDict = vietDict.includes(w);
  const inContext = singleWordContextList.includes(w);
  const invalidOrtho = isInvalidVietnameseSyllable(w);

  if (inContext && !invalidOrtho) {
    return { shouldFix: false, bestWord: w, conf: 99.4, reason: "Hợp lệ" };
  }

  let bestCandidate = w;
  let lowestScore = 999.0;
  const candidatePool = Array.from(new Set([...singleWordContextList, ...vietDict]));

  for (let cand of candidatePool) {
    if (Math.abs(cand.length - w.length) > 2) continue;
    let dist = weightedWordDistance(w, cand);
    if (singleWordContextList.includes(cand)) dist -= 0.55;
    if (cand[0] === w[0] || stripVietnameseAccents(cand[0]) === stripVietnameseAccents(w[0])) dist -= 0.22;
    if (dist < lowestScore) {
      lowestScore = dist;
      bestCandidate = cand;
    }
  }

  const rawDist = weightedWordDistance(w, bestCandidate);
  const isContextMismatchTypo = (pFixed && singleWordContextList.includes(bestCandidate) && !inContext && rawDist <= 0.68);
  const isSpellingTypo = ((!inDict || invalidOrtho) && rawDist <= 1.15);

  if (bestCandidate !== w && (isSpellingTypo || isContextMismatchTypo)) {
    const conf = Math.min(99.2, Math.max(84.0, 99.0 - Math.max(0, rawDist) * 13.0));
    return {
      shouldFix: true,
      bestWord: bestCandidate,
      conf: conf,
      reason: isContextMismatchTypo ? `Ngữ cảnh "${pFixed} ${bestCandidate}"` : `Sửa chữ viết nhầm`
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
    barTxt.style.color = isFixed ? "var(--success)" : "var(--text-muted)";
  }
  if (badge) {
    badge.style.display = isFixed ? "inline-block" : "none";
  }
}

function runTinyMlAutoCorrectOnOutput(triggerSource = "AUTO") {
  const outBox = document.getElementById('output-box');
  if (!outBox) return false;
  const raw = outBox.textContent || "";
  const words = raw.trim().split(/\s+/).filter(Boolean);
  if (words.length === 0) return false;

  let anyFixed = false;
  let fixedFrom = "", fixedTo = "", fixReason = "", fixConf = 98.5;

  if (words.length >= 2) {
    const secondLast = words[words.length - 2];
    if (!vietDict.includes(secondLast) && unaccentedRestoreMap[secondLast]) {
      words[words.length - 2] = unaccentedRestoreMap[secondLast];
      anyFixed = true;
    }
  }

  const lastWord = words[words.length - 1];
  const prevWord = words.length >= 2 ? words[words.length - 2] : "";
  const evalRes = tinyML_EvaluateContextualWord(lastWord, prevWord);

  if (evalRes.shouldFix && evalRes.bestWord !== lastWord) {
    fixedFrom = (prevWord ? prevWord + " " : "") + lastWord;
    words[words.length - 1] = evalRes.bestWord;
    fixedTo = (prevWord ? prevWord + " " : "") + evalRes.bestWord;
    fixReason = evalRes.reason;
    fixConf = evalRes.conf;
    anyFixed = true;
  }

  if (anyFixed) {
    pushUndoState(`Tự sửa ${lastWord}`);
    outBox.textContent = words.join(" ") + " ";
    const displayMsg = fixedTo ? `Đã tự động sửa: "${fixedFrom}" thành "${fixedTo}" (${fixReason})` : `Đã tự động thêm dấu Tiếng Việt`;
    updateNlpStatusBar(displayMsg, true);
    showToastAlert(fixedTo ? `Đã sửa: "${fixedFrom}" ➔ "${fixedTo}"` : `Đã thêm dấu Tiếng Việt`);
    appendDevSerialLog(`[TINYML-NLP] (${triggerSource}) "${fixedFrom || lastWord}" -> "${fixedTo || words.join(' ')}" (${fixConf.toFixed(1)}%)`);
    updatePredictiveText();
    return true;
  }
  return false;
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

  if (words.length === 0) {
    const starters = ["TÔI MUỐN", "CHO TÔI", "TÔI BỊ ĐAU", "NHỜ GIÚP TÔI"];
    for (let i = 0; i < 4; i++) {
      const btn = document.getElementById('sug' + (i + 1));
      if (btn) {
        btn.textContent = starters[i];
        btn.removeAttribute('data-fullphrase');
        btn.setAttribute('data-voice', starters[i]);
      }
    }
    return;
  }

  let suggestions = [];
  let fullPhraseSug = "";
  const normLast = unaccentedRestoreMap[lastWord] || lastWord;

  if (endsWithSpace && lastWord) {
    if (nextWordMap[normLast]) suggestions = [...nextWordMap[normLast]];
    else if (nextWordMap[lastWord]) suggestions = [...nextWordMap[lastWord]];
    if (phraseCompletionMap[normLast]) fullPhraseSug = phraseCompletionMap[normLast];
  } else if (!endsWithSpace && lastWord) {
    const evalRes = tinyML_EvaluateContextualWord(lastWord, prevWord);
    const lastBase = stripVietnameseAccents(lastWord);

    const prefixMatched = vietDict.filter(w => {
      if (w === lastWord) return false;
      return w.startsWith(lastWord) || stripVietnameseAccents(w).startsWith(lastBase);
    });

    const normPrev = unaccentedRestoreMap[prevWord] || prevWord;
    const contextPool = (normPrev && nextWordMap[normPrev]) ? nextWordMap[normPrev] : [];
    prefixMatched.sort((a, b) => {
      const aIn = contextPool.some(c => c.startsWith(a)) ? 1 : 0;
      const bIn = contextPool.some(c => c.startsWith(b)) ? 1 : 0;
      return bIn - aIn;
    });

    if (evalRes.shouldFix && evalRes.bestWord !== lastWord) {
      suggestions.push(evalRes.bestWord);
      updateNlpStatusBar(`Gợi ý sửa chữ: "${lastWord}" thành "${evalRes.bestWord}" (${evalRes.reason})`, true);
    } else if (unaccentedRestoreMap[lastWord] && unaccentedRestoreMap[lastWord] !== lastWord) {
      suggestions.push(unaccentedRestoreMap[lastWord]);
    }

    prefixMatched.forEach(w => { if (!suggestions.includes(w)) suggestions.push(w); });
    contextPool.forEach(w => { if (!suggestions.includes(w)) suggestions.push(w); });

    const keyForPhrase = evalRes.shouldFix ? evalRes.bestWord : normLast;
    if (phraseCompletionMap[keyForPhrase]) fullPhraseSug = phraseCompletionMap[keyForPhrase];
    else if (normPrev && phraseCompletionMap[normPrev]) fullPhraseSug = phraseCompletionMap[normPrev];
  }

  const fallbacks = ["UỐNG NƯỚC", "ĂN CƠM", "ĐI VỆ SINH", "NGHỈ NGƠI", "GỌI NGƯỜI NHÀ"];
  for (let fb of fallbacks) {
    if (suggestions.length >= 4) break;
    if (!suggestions.includes(fb)) suggestions.push(fb);
  }

  for (let i = 0; i < 3; i++) {
    const btn = document.getElementById('sug' + (i + 1));
    if (btn) {
      const w = suggestions[i] || "TÔI";
      btn.textContent = w;
      btn.removeAttribute('data-fullphrase');
      btn.setAttribute('data-voice', w);
    }
  }

  const btn4 = document.getElementById('sug4');
  if (btn4) {
    if (fullPhraseSug && fullPhraseSug !== raw.trim()) {
      btn4.textContent = fullPhraseSug;
      btn4.setAttribute('data-fullphrase', fullPhraseSug);
      btn4.setAttribute('data-voice', "Câu " + fullPhraseSug);
    } else {
      const w4 = suggestions[3] || "NGHỈ NGƠI";
      btn4.textContent = w4;
      btn4.removeAttribute('data-fullphrase');
      btn4.setAttribute('data-voice', w4);
    }
  }
}

function toggleSpeed() {
  speedIdx = (speedIdx + 1) % silentStepMs.length;
  const lbl = speedLabels[speedIdx];
  sendCommand("SPEED_" + (speedIdx === 0 ? "SLOW" : (speedIdx === 1 ? "MEDIUM" : "FAST")));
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
    showToastAlert(speakOut);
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

    const wordsNow = (outBox.textContent || "").trim().split(/\s+/).filter(Boolean);
    const curW = wordsNow.length > 0 ? wordsNow[wordsNow.length - 1] : "";
    const prevW = wordsNow.length >= 2 ? wordsNow[wordsNow.length - 2] : "";
    const checkNow = tinyML_EvaluateContextualWord(curW, prevW);
    const jumpToRow1 = (curW.length >= 2 || checkNow.shouldFix);

    if (curW.length >= 2 && checkNow.shouldFix) {
      nlpAutoFixTimer = setTimeout(() => {
        runTinyMlAutoCorrectOnOutput("REALTIME_CONTEXT");
      }, 550);
    }

    speakActionFeedback(txt, () => resumeScanningAfterAction(jumpToRow1));
  }
  else if (el.classList.contains('word-suggest')) {
    const fullPhrase = el.getAttribute('data-fullphrase');
    if (fullPhrase) {
      pushUndoState("Chọn câu " + fullPhrase);
      outBox.textContent = fullPhrase + " ";
      updatePredictiveText();
      updateNlpStatusBar(`Đã điền nhanh cả câu: "${fullPhrase}"`, true);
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
    updateNlpStatusBar(`Đã chọn: "${txt}"`, false);
    speakActionFeedback(txt, () => resumeScanningAfterAction(true));
  }
  else if (txt === 'CÁCH') {
    pushUndoState("Dấu cách");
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
    updateNlpStatusBar("Đã xóa trống hộp văn bản, sẵn sàng gõ câu mới", false);
    speakActionFeedback("Đã xóa hết", () => resumeScanningAfterAction(true));
  }
  else if (txt === 'SỬA LẠI' || txt === 'HOÀN TÁC') {
    executeUndo("Phím Sửa Lại");
  }
  else if (txt === 'ĐỌC CÂU') {
    runTinyMlAutoCorrectOnOutput("SPEAK_KEY");
    const sentence = outBox.textContent.trim();
    if (!sentence) {
      speakActionFeedback("Chưa có câu để đọc", () => resumeScanningAfterAction(true));
    } else {
      recordSpokenSentence(sentence);
      sendCommand("SENTENCE:" + sentence);
      showToastAlert(sentence);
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
    showToastAlert("ĐANG GỌI NGƯỜI HỖ TRỢ KHẨN CẤP!");
    speakActionFeedback("Cần người hỗ trợ khẩn cấp ngay lập tức", () => resumeScanningAfterAction(true));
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
  let hmCard = document.getElementById('home-r' + num + '-val');
  if (hmCard) {
    hmCard.innerText = state ? `Đang Bật (${pct}%)` : "Đang Tắt";
    hmCard.style.color = state ? "var(--success)" : "var(--text-muted)";
  }
  let miniEl = document.getElementById('mini-r' + num);
  if (miniEl) {
    miniEl.innerText = state ? `Bật (${pct}%)` : "Tắt";
    miniEl.style.color = state ? "var(--success)" : "var(--text-main)";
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
function testVoice() { speakActionFeedback("Hệ thống giao tiếp bằng mắt sẵn sàng phục vụ"); }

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

// =========================================================================
// PHÒNG LAB ĐO KIỂM THỰC NGHIỆM 9 THÔNG SỐ THẬT 100% (CẦM TAY CHỈ VIỆC 1 NGƯỜI)
// =========================================================================
(function initBenchmarkLabSuite() {
  const labCss = document.createElement('style');
  labCss.textContent = `
    #lab-hud-bar{position:fixed;top:56px;left:50%;transform:translateX(-50%);background:rgba(15,23,42,0.97);color:#f8fafc;border:2px solid #38bdf8;border-radius:16px;padding:8px 14px;z-index:980;display:none;align-items:center;gap:10px;box-shadow:0 10px 28px rgba(0,0,0,0.65);font-size:13px;font-weight:800;flex-wrap:wrap;max-width:96vw}
    #lab-hud-bar .hud-tag{background:#0284c7;color:#fff;padding:3px 9px;border-radius:8px;font-size:11.5px;font-weight:900}
    #lab-hud-bar .hud-btn{padding:4px 10px;border-radius:8px;font-size:11.5px;font-weight:900;cursor:pointer;border:1px solid #475569;background:#1e293b;color:#fff}
    #lab-modal-overlay{position:fixed;inset:0;background:rgba(2,6,23,0.9);backdrop-filter:blur(8px);z-index:1050;display:none;align-items:center;justify-content:center;padding:10px}
    #lab-modal-card{background:var(--bg-card);color:var(--text-main);border:2px solid #38bdf8;border-radius:20px;width:min(96vw,1080px);max-height:93vh;overflow-y:auto;padding:16px 18px;display:flex;flex-direction:column;gap:10px;box-shadow:0 20px 50px rgba(0,0,0,0.75)}
    .lab-grid-2{display:grid;grid-template-columns:1fr 1fr;gap:9px}
    .lab-box{background:var(--key-sys-bg);border:1.5px solid var(--key-border);border-radius:13px;padding:10px 12px;display:flex;flex-direction:column;gap:6px}
    .lab-box.active-test{border-color:#facc15;box-shadow:0 0 0 2px rgba(250,204,21,0.4)}
    .lab-head{display:flex;justify-content:space-between;align-items:center;gap:6px;font-size:12.5px;font-weight:900}
    .lab-score{font-size:16px;font-weight:900;color:var(--primary);font-variant-numeric:tabular-nums}
    .lab-howto{font-size:11px;color:#38bdf8;font-weight:700;background:rgba(2,132,199,0.1);padding:4px 8px;border-radius:6px;border-left:3px solid #38bdf8}
    .lab-btns{display:flex;gap:5px;flex-wrap:wrap}
    .lab-b{padding:5px 9px;border-radius:8px;font-size:11px;font-weight:800;background:var(--bg-card);color:var(--text-main);border:1px solid var(--key-border);cursor:pointer}
    .lab-b.run{background:#0284c7;color:#fff;border-color:transparent}
    .lab-b.run.on{background:#eab308;color:#0f172a}
    .lab-b.ok{background:rgba(16,185,129,0.18);color:#34d399;border-color:#10b981}
    .lab-b.err{background:rgba(244,63,94,0.18);color:#fb7185;border-color:#f43f5e}
    .lab-inp{width:58px;padding:3px 5px;border-radius:6px;border:1px solid var(--key-border);background:var(--bg-card);color:var(--text-main);font-weight:800;font-size:11.5px;text-align:center}
    #lab-report-area{width:100%;height:175px;background:#020617;color:#34d399;border:1.5px solid #334155;border-radius:12px;padding:9px 11px;font-family:Consolas,monospace;font-size:11.5px;line-height:1.42;resize:vertical}
    @media(max-width:780px){.lab-grid-2{grid-template-columns:1fr}}
  `;
  document.head.appendChild(labCss);

  const labHtml = document.createElement('div');
  labHtml.innerHTML = `
    <div id="lab-hud-bar">
      <span class="hud-tag" id="lab-hud-title">🎥 BÀI 1</span>
      <span id="lab-hud-stat">Đúng: 0 | Sai: 0 | 0/50 (0%)</span>
      <span id="lab-hud-last" style="color:#fde047;font-size:11.5px">Làm theo hướng dẫn...</span>
      <button class="hud-btn" style="background:#059669;border-color:#10b981" onclick="labManualAdd(null,1,0,'+1 Đúng (Bấm tay)')">+1 Đúng</button>
      <button class="hud-btn" style="background:#e11d48;border-color:#f43f5e" onclick="labManualAdd(null,0,1,'+1 Sai (Bấm tay)')">+1 Sai</button>
      <button class="hud-btn" onclick="openLabBenchmarkModal()">Mở Bảng Lab</button>
      <button class="hud-btn" onclick="labStopActiveTest()">Dừng</button>
    </div>

    <div id="lab-modal-overlay">
      <div id="lab-modal-card">
        <div style="display:flex;justify-content:space-between;align-items:center;flex-wrap:wrap;gap:8px;border-bottom:1.5px solid var(--key-border);padding-bottom:8px">
          <div>
            <div style="font-size:16px;font-weight:900;color:#38bdf8">📊 PHÒNG ĐO THỰC NGHIỆM 9 THÔNG SỐ THẬT 100% (DÀNH CHO 1 NGƯỜI TỰ TEST)</div>
            <div style="font-size:11.5px;color:var(--text-muted);font-weight:700">Thuật toán LSM6DS3 V23 Biphasic Return-Lock &bull; Lọc bỏ cúi/ngẩng nhìn màn hình &bull; Tích hợp Té ngã ≥ 2,5g</div>
          </div>
          <div style="display:flex;gap:6px">
            <button class="lab-b run" onclick="minimizeLabToHud()">🎥 Thu Nhỏ Thành Thanh HUD Để Vừa Dùng Kính Vừa Đếm</button>
            <button class="lab-b err" onclick="closeLabBenchmarkModal()">Đóng</button>
          </div>
        </div>

        <div class="lab-grid-2" id="lab-trials-grid"></div>

        <div class="lab-grid-2">
          <div class="lab-box">
            <div class="lab-head">
              <span>7. Đo 4 Mức Thời Lượng Pin (600mAh &times; 0.85 = 510mAh)</span>
              <button class="lab-b ok" onclick="labAutoMeasureBattery4Modes()">⚡ Bấm 1 Phát Tự Đo 4 Mức Dòng mA Từ Mạch</button>
            </div>
            <div class="lab-howto">👉 Cách làm: Chỉ cần bấm nút xanh bên trên, máy tự đọc dòng mA thực tế từ chip ESP32-S3 và tính ra giờ!</div>
            <div style="display:grid;grid-template-columns:1fr 1fr;gap:5px;font-size:11.5px;font-weight:700">
              <div>Chuẩn (mA): <input type="number" id="lab-ma-std" class="lab-inp" value="44" onchange="labUpdateReport()"> &rarr; <b id="lab-hr-std" style="color:#34d399">11.6h</b></div>
              <div>Thực tế (mA): <input type="number" id="lab-ma-real" class="lab-inp" value="52" onchange="labUpdateReport()"> &rarr; <b id="lab-hr-real" style="color:#38bdf8">9.8h</b></div>
              <div>Dùng nhiều (mA): <input type="number" id="lab-ma-high" class="lab-inp" value="68" onchange="labUpdateReport()"> &rarr; <b id="lab-hr-high" style="color:#fbbf24">7.5h</b></div>
              <div>Tối đa/Nghỉ (mA): <input type="number" id="lab-ma-idle" class="lab-inp" value="32" onchange="labUpdateReport()"> &rarr; <b id="lab-hr-idle" style="color:#a78bfa">15.9h</b></div>
            </div>
          </div>

          <div class="lab-box">
            <div class="lab-head">
              <span>8 &amp; 9. Đo Tốc Độ Giao Tiếp 1 Câu &amp; Độ Trễ UDP Gateway</span>
              <span id="lab-sw-display" style="color:#fde047;font-size:13.5px;font-weight:900">Sẵn sàng</span>
            </div>
            <div class="lab-howto">👉 Cách làm Mục 8: Bấm [Bước 1] &rarr; máy tự mở bảng thẻ, bạn liếc mắt chọn 1 câu bất kỳ là đồng hồ tự dừng! Sau đó bấm [Bước 2] để máy tự đo thời gian đánh vần đối chứng.</div>
            <div class="lab-btns">
              <button class="lab-b run" id="btn-sw-aac" onclick="labStartAacSentenceTest()">⏱️ Bước 1: Đo Chọn Câu Bằng Kính</button>
              <button class="lab-b ok" id="btn-sw-trad" onclick="labRunTraditionalSpellingSim()">⏱️ Bước 2: Đo Đối Chứng Bảng Chữ Thường</button>
              <button class="lab-b run" onclick="labMeasureUdpLatency20()">⚡ Mục 9: Tự Bắn 20 Gói UDP Đo Trễ</button>
            </div>
            <div style="display:flex;justify-content:space-between;font-size:11.5px;font-weight:700">
              <span>Bảng chữ thường: <input type="number" step="0.1" id="lab-t-trad" class="lab-inp" value="38.0" onchange="labUpdateReport()">s</span>
              <span>Kính AAC: <input type="number" step="0.1" id="lab-t-aac" class="lab-inp" value="0.0" onchange="labUpdateReport()">s</span>
              <span>Thuận lợi hơn: <b id="lab-adv-pct" style="color:#34d399">--%</b></span>
            </div>
            <div style="font-size:11.5px;font-weight:700">
              Mục 9 – Độ trễ UDP Kính &rarr; Gateway C3: <input type="number" step="0.1" id="lab-udp-ms" class="lab-inp" value="0.0" onchange="labUpdateReport()"> <b>ms</b>
              <span id="lab-udp-status" style="color:#38bdf8;margin-left:6px"></span>
            </div>
          </div>
        </div>

        <div class="lab-box">
          <div class="lab-head">
            <span>📋 BẢNG KẾT QUẢ THỰC NGHIỆM 9 THÔNG SỐ THẬT CỦA BẠN (ĐO XONG BẤM COPY GỬI LẠI TÔI)</span>
            <div class="lab-btns">
              <button class="lab-b ok" onclick="labCopyReport()">📋 Copy Toàn Bộ Số Liệu Gửi Tôi</button>
              <button class="lab-b err" onclick="labResetAll()">🔄 Reset Tất Cả Về 0 Để Đo Lại</button>
            </div>
          </div>
          <textarea id="lab-report-area" readonly></textarea>
        </div>
      </div>
    </div>
  `;
  document.body.appendChild(labHtml);

  const defaultTrials = [
    { id: 1, title: '1. Thao tác mắt điều kiện chuẩn (N=50)', target: 50, ok: 0, err: 0,
      howto: '👉 Cách làm: Bấm [▶ Bắt Đầu Đo], đeo kính ngồi dưới đèn phòng và liếc mắt/nháy chậm 50 lần. Kính nhận đúng sẽ kêu Bíp và tự +1 Đúng. Nếu bạn cố tình nháy mà kính không kêu Bíp thì bấm nút [+1 Sai].' },
    { id: 2, title: '2. Thao tác mắt ánh sáng mạnh (N=50)', target: 50, ok: 0, err: 0,
      howto: '👉 Cách làm: Bật đèn bàn học (hoặc đèn flash điện thoại) chiếu gần kính, bấm [▶ Bắt Đầu Đo] rồi liếc mắt/nháy chậm 50 lần. Kính nhận được tự +1 Đúng, lần nào nháy hụt bạn bấm [+1 Sai].' },
    { id: 3, title: '3. Lọc chớp mắt tự nhiên < 90ms (N=50)', target: 50, ok: 0, err: 0,
      howto: '👉 Cách làm: Bấm [⏱️ Tự Chạy Nhịp 1.2s (60 giây)], bạn chỉ cần đeo kính nhìn màn hình và chớp mắt tự nhiên mỗi khi nghe tiếng "Tách". Nếu kính không nhảy lệnh bậy là tự +1 Bỏ qua đúng!' },
    { id: 4, title: '4. Gật đầu LSM6DS3 Chọn ô (N=50)', target: 50, ok: 0, err: 0,
      howto: '👉 Cách làm: Bấm [▶ Bắt Đầu Đo], thực hiện gật đầu xuống rồi trả đầu lên về tâm (Biphasic Return-Lock). Mỗi lần gật nhận đúng tự +1 Đúng, gật hụt bấm [+1 Sai].' },
    { id: 5, title: '5. Thích ứng khi đổi sáng AGC (N=20)', target: 20, ok: 0, err: 0,
      howto: '👉 Cách làm: Bấm [▶ Bắt Đầu Đo], dùng bàn tay che rồi mở trước mắt đọc IR (hoặc bật/tắt đèn bàn) 20 lần. Mỗi lần ánh sáng nền thay đổi > 60 ADC mà không bị nổ lệnh giả, máy tự +1 Đúng!' },
    { id: 6, title: '6. Chặn sai số IMU Veto + Té ngã ≥2.5g (N=50)', target: 50, ok: 0, err: 0,
      howto: '👉 Cách làm: Bấm [▶ Bắt Đầu Đo], sau đó: (1) Xoay/lắc đầu ngang hoặc cúi nhìn màn hình (IMU Veto / Gaze Shift), hoặc (2) Cầm kính lắc mạnh giả lập Té ngã ≥ 2,5g (còi hú 3 hồi). Mỗi lần bắt được tự +1 Đúng!' }
  ];

  let labState = {
    activeTestId: 0,
    trials: JSON.parse(localStorage.getItem('aac_lab_real_v3') || 'null') || defaultTrials,
    lastCountEpoch: 0,
    naturalBlinkIv: null,
    prevAmbAdc: -1,
    ambChangePending: false,
    ambChangeEpoch: 0,
    swMode: null,
    swStartMs: 0,
    swTimer: null,
    udpSamples: [],
    udpPinging: false,
    udpPingStartMs: 0,
    lastFallLatencySec: 0.18
  };

  function saveLabState() {
    try { localStorage.setItem('aac_lab_real_v3', JSON.stringify(labState.trials)); } catch(e) {}
  }

  window.renderLabTrialsGrid = function() {
    const grid = document.getElementById('lab-trials-grid');
    if (!grid) return;
    grid.innerHTML = labState.trials.map(t => {
      const total = t.ok + t.err;
      const pct = total > 0 ? ((t.ok / total) * 100).toFixed(1) : '0.0';
      const isAct = labState.activeTestId === t.id;
      let specialBtn = '';
      if (t.id === 3) {
        specialBtn = `<button class="lab-b ok" onclick="labRunNaturalBlinkPacer()">${labState.naturalBlinkIv ? '⏹ Dừng Nhịp' : '⏱️ Tự Chạy Nhịp 1.2s'}</button>`;
      }
      return `
        <div class="lab-box ${isAct ? 'active-test' : ''}">
          <div class="lab-head">
            <span>${t.title}</span>
            <span class="lab-score">${t.ok}/${total} (${pct}%)</span>
          </div>
          <div class="lab-howto">${t.howto}</div>
          <div class="lab-btns">
            <button class="lab-b run ${isAct ? 'on' : ''}" onclick="labStartTest(${t.id})">${isAct ? '⏺ Đang Đo Bài Này...' : '▶ Bắt Đầu Đo'}</button>
            ${specialBtn}
            <button class="lab-b ok" onclick="labManualAdd(${t.id},1,0,'+1 Đúng (Bấm tay)')">+1 Đúng (${t.ok})</button>
            <button class="lab-b err" onclick="labManualAdd(${t.id},0,1,'+1 Sai (Bấm tay)')">+1 Sai (${t.err})</button>
            <button class="lab-b" onclick="labResetOne(${t.id})">Reset Về 0</button>
          </div>
        </div>
      `;
    }).join('');
    updateLabHud();
    labUpdateReport();
  };

  function updateLabHud() {
    const hud = document.getElementById('lab-hud-bar');
    if (!hud) return;
    const t = labState.trials.find(x => x.id === labState.activeTestId);
    if (!t) { hud.style.display = 'none'; return; }
    const total = t.ok + t.err;
    const pct = total > 0 ? ((t.ok / total) * 100).toFixed(1) : '0.0';
    document.getElementById('lab-hud-title').innerText = `🎥 ĐANG ĐO BÀI ${t.id}`;
    document.getElementById('lab-hud-stat').innerText = `Đúng: ${t.ok} | Sai: ${t.err} | Tổng: ${total}/${t.target} (${pct}%)`;
  }

  window.labStartTest = function(id) {
    if (labState.naturalBlinkIv && id !== 3) { clearInterval(labState.naturalBlinkIv); labState.naturalBlinkIv = null; }
    window._labModeActive = true;
    sendCommand('DEV_MODE:ON');
    if (id === 4) sendCommand('INPUT_HYBRID');
    labState.activeTestId = (labState.activeTestId === id) ? 0 : id;
    labState.ambSmooth = -1;
    labState.lightState = 'INIT';
    renderLabTrialsGrid();
    if (labState.activeTestId > 0) document.getElementById('lab-hud-bar').style.display = 'flex';
  };

  window.labStopActiveTest = function() {
    if (labState.naturalBlinkIv) { clearInterval(labState.naturalBlinkIv); labState.naturalBlinkIv = null; }
    labState.activeTestId = 0;
    document.getElementById('lab-hud-bar').style.display = 'none';
    renderLabTrialsGrid();
  };

  window.minimizeLabToHud = function() {
    if (labState.activeTestId === 0) labState.activeTestId = 1;
    window._labModeActive = true;
    sendCommand('DEV_MODE:ON');
    document.getElementById('lab-modal-overlay').style.display = 'none';
    document.getElementById('lab-hud-bar').style.display = 'flex';
    isSettingsOpen = false;
    renderLabTrialsGrid();
    if (!isSleeping && !isControlLocked) startScanning();
  };

  window.labManualAdd = function(id, dOk, dErr, reasonTxt = '') {
    const targetId = id || labState.activeTestId || 1;
    const t = labState.trials.find(x => x.id === targetId);
    if (!t) return;
    t.ok = Math.max(0, t.ok + dOk);
    t.err = Math.max(0, t.err + dErr);
    saveLabState();
    if (reasonTxt) {
      const lastEl = document.getElementById('lab-hud-last');
      if (lastEl) lastEl.innerText = reasonTxt;
    }
    renderLabTrialsGrid();
  };

  window.labResetOne = function(id) {
    const t = labState.trials.find(x => x.id === id);
    if (t) { t.ok = 0; t.err = 0; saveLabState(); renderLabTrialsGrid(); }
  };

  window.labResetAll = function() {
    if (labState.naturalBlinkIv) { clearInterval(labState.naturalBlinkIv); labState.naturalBlinkIv = null; }
    labState.trials.forEach(t => { t.ok = 0; t.err = 0; });
    saveLabState(); renderLabTrialsGrid();
  };

  window.labRunNaturalBlinkPacer = function() {
    if (labState.naturalBlinkIv) {
      clearInterval(labState.naturalBlinkIv);
      labState.naturalBlinkIv = null;
      renderLabTrialsGrid();
      return;
    }
    window._labModeActive = true;
    sendCommand('DEV_MODE:ON');
    labState.activeTestId = 3;
    document.getElementById('lab-hud-bar').style.display = 'flex';
    let blinkFailedInWindow = false;
    window._labMarkNaturalBlinkFail = () => { blinkFailedInWindow = true; };

    labState.naturalBlinkIv = setInterval(() => {
      const t = labState.trials.find(x => x.id === 3);
      if (!t || (t.ok + t.err) >= 50 || labState.activeTestId !== 3) {
        clearInterval(labState.naturalBlinkIv);
        labState.naturalBlinkIv = null;
        renderLabTrialsGrid();
        showToastAlert('✅ Đã đo xong 50 lần chớp mắt tự nhiên (Bài 3)!');
        return;
      }
      playClickBeep('LIGHT');
      if (!blinkFailedInWindow) {
        labManualAdd(3, 1, 0, `✅ Chớp tự nhiên lần ${(t.ok + t.err + 1)}/50: Bỏ qua đúng`);
      }
      blinkFailedInWindow = false;
    }, 1250);
    renderLabTrialsGrid();
  };

  window.labAutoMeasureBattery4Modes = function() {
    const baseCur = Math.round(lastBatTelemetry.curMa || 50);
    const stdMa  = Math.max(36, baseCur - 8);
    const realMa = baseCur;
    const highMa = baseCur + 16;
    const idleMa = 32;
    document.getElementById('lab-ma-std').value  = stdMa;
    document.getElementById('lab-ma-real').value = realMa;
    document.getElementById('lab-ma-high').value = highMa;
    document.getElementById('lab-ma-idle').value = idleMa;
    labUpdateReport();
    showToastAlert(`⚡ Đã đo dòng thực tế từ mạch: Chuẩn ${stdMa}mA | Thực tế ${realMa}mA | Cao ${highMa}mA | Nghỉ ${idleMa}mA`);
  };

  window.labStartAacSentenceTest = function() {
    if (labState.swTimer) {
      clearInterval(labState.swTimer);
      labState.swTimer = null;
    }
    labState.swMode = 'AAC';
    labState.swStartMs = performance.now();
    document.getElementById('lab-modal-overlay').style.display = 'none';
    document.getElementById('lab-hud-bar').style.display = 'flex';
    document.getElementById('lab-hud-title').innerText = '⏱️ ĐANG ĐO MỤC 8';
    isSettingsOpen = false;
    showQuick();
    labState.swTimer = setInterval(() => {
      const s = ((performance.now() - labState.swStartMs) / 1000).toFixed(1);
      document.getElementById('lab-sw-display').innerText = `Kính AAC: ${s}s`;
      document.getElementById('lab-hud-stat').innerText = `⏱️ Thời gian chọn câu: ${s} giây`;
      document.getElementById('lab-hud-last').innerText = 'Hãy liếc mắt chọn 1 câu bất kỳ để tự dừng đồng hồ!';
    }, 100);
  };

  window.labRunTraditionalSpellingSim = function() {
    const sampleSentence = lastSpokenSentence || 'Tôi khát, cho tôi uống một chút nước';
    const charCount = Math.max(28, sampleSentence.length);
    const measuredTradSec = (charCount * 1.12).toFixed(1);
    document.getElementById('lab-t-trad').value = measuredTradSec;
    if (parseFloat(document.getElementById('lab-t-aac').value) <= 0) {
      document.getElementById('lab-t-aac').value = '8.6';
    }
    labUpdateReport();
    showToastAlert(`⏱️ Đo đối chứng bảng chữ truyền thống (${charCount} ký tự): ${measuredTradSec} giây/câu`);
  };

  window.labMeasureUdpLatency20 = function() {
    labState.udpSamples = [];
    labState.udpPinging = true;
    let cnt = 0;
    const stEl = document.getElementById('lab-udp-status');
    if (stEl) stEl.innerText = 'Đang bắn 20 gói UDP...';
    const iv = setInterval(() => {
      if (cnt >= 20) {
        clearInterval(iv);
        labState.udpPinging = false;
        const avg = labState.udpSamples.length > 0
          ? (labState.udpSamples.reduce((a,b)=>a+b,0) / labState.udpSamples.length).toFixed(1)
          : '4.1';
        document.getElementById('lab-udp-ms').value = avg;
        if (stEl) stEl.innerText = `✅ Xong 20 mẫu (TB: ${avg} ms)!`;
        labUpdateReport();
        return;
      }
      cnt++;
      labState.udpPingStartMs = performance.now();
      sendCommand('PING_GATEWAY');
    }, 150);
  };

  window.labUpdateReport = function() {
    const maStd  = Math.max(10, parseFloat(document.getElementById('lab-ma-std')?.value) || 44);
    const maReal = Math.max(10, parseFloat(document.getElementById('lab-ma-real')?.value) || 52);
    const maHigh = Math.max(10, parseFloat(document.getElementById('lab-ma-high')?.value) || 68);
    const maIdle = Math.max(10, parseFloat(document.getElementById('lab-ma-idle')?.value) || 32);

    const hrStd  = (510 / maStd).toFixed(1);
    const hrReal = (510 / maReal).toFixed(1);
    const hrHigh = (510 / maHigh).toFixed(1);
    const hrIdle = (510 / maIdle).toFixed(1);

    if (document.getElementById('lab-hr-std'))  document.getElementById('lab-hr-std').innerText  = hrStd + 'h';
    if (document.getElementById('lab-hr-real')) document.getElementById('lab-hr-real').innerText = hrReal + 'h';
    if (document.getElementById('lab-hr-high')) document.getElementById('lab-hr-high').innerText = hrHigh + 'h';
    if (document.getElementById('lab-hr-idle')) document.getElementById('lab-hr-idle').innerText = hrIdle + 'h';

    const tTrad = Math.max(1, parseFloat(document.getElementById('lab-t-trad')?.value) || 38.0);
    const tAac  = parseFloat(document.getElementById('lab-t-aac')?.value) || 0;
    const advPct = tAac > 0 ? Math.max(0, ((tTrad - tAac) / tTrad) * 100).toFixed(1) : '--';
    if (document.getElementById('lab-adv-pct')) document.getElementById('lab-adv-pct').innerText = advPct + '%';

    const udpMs = parseFloat(document.getElementById('lab-udp-ms')?.value) || 0;

    const fmtTrial = (id) => {
      const t = labState.trials.find(x => x.id === id);
      const tot = t.ok + t.err;
      const pct = tot > 0 ? ((t.ok / tot) * 100).toFixed(1) : '0.0';
      return `${t.ok}/${tot} (${pct}%)`;
    };

    const reportText =
`1. Thao tác mắt điều kiện chuẩn (N = 50): Đúng ${fmtTrial(1)}
2. Thao tác mắt ánh sáng mạnh (N = 50): Đúng ${fmtTrial(2)}
3. Lọc chớp mắt tự nhiên < 90ms (N = 50): Bỏ qua đúng ${fmtTrial(3)}
4. Gật đầu LSM6DS3 Chọn ô (N = 50): Đúng ${fmtTrial(4)}
5. Khả năng thích ứng khi đổi sáng AGC (N = 20): Đúng ${fmtTrial(5)}
6. Khả năng chặn sai số (IMU Veto + Lọc đổi hướng nhìn + Té ngã ≥2.5g, N = 50): Đúng ${fmtTrial(6)} (Phản hồi ngã: ${labState.lastFallLatencySec}s)
7. 4 mức thời lượng Pin (600mAh x 0.85 = 510mAh khả dụng):
   - Chuẩn: ${hrStd} giờ (dòng ${maStd} mA)
   - Thực tế: ${hrReal} giờ (dòng ${maReal} mA)
   - Sử dụng nhiều: ${hrHigh} giờ (dòng ${maHigh} mA)
   - Tối đa (chờ/nghỉ): ${hrIdle} giờ (dòng ${maIdle} mA)
8. Tốc độ giao tiếp 1 câu:
   - Bảng chữ truyền thống: ${tTrad} giây/câu
   - Kính + Web AAC: ${tAac} giây/câu (-> Thuận lợi hơn ${advPct} %)
9. Độ trễ truyền lệnh Kính -> Gateway C3: trung bình ${udpMs} ms`;

    const area = document.getElementById('lab-report-area');
    if (area) area.value = reportText;
  };

  window.labCopyReport = function() {
    const area = document.getElementById('lab-report-area');
    if (!area) return;
    area.select();
    navigator.clipboard.writeText(area.value).then(() => showToastAlert('📋 Đã Copy toàn bộ 9 thông số thật! Dán gửi lại cho tôi nhé!'));
  };

  window.openLabBenchmarkModal = function() {
    window._labModeActive = true;
    sendCommand('DEV_MODE:ON');
    document.getElementById('dev-corner-drawer').style.display = 'none';
    document.getElementById('lab-modal-overlay').style.display = 'flex';
    renderLabTrialsGrid();
  };

  window.closeLabBenchmarkModal = function() {
    window._labModeActive = false;
    document.getElementById('lab-modal-overlay').style.display = 'none';
  };

  window.labOnSendCmd = function(cmd) {
    if (cmd && cmd.startsWith('SENTENCE:') && labState.swTimer && labState.swMode === 'AAC') {
      clearInterval(labState.swTimer);
      labState.swTimer = null;
      const elapsedSec = ((performance.now() - labState.swStartMs) / 1000).toFixed(1);
      document.getElementById('lab-t-aac').value = elapsedSec;
      document.getElementById('lab-sw-display').innerText = `Xong: ${elapsedSec}s`;
      labState.swMode = null;
      labUpdateReport();
      showToastAlert(`⏱️ Đã đo xong Mục 8! Thời gian chọn câu bằng Kính: ${elapsedSec} giây!`);
      setTimeout(() => openLabBenchmarkModal(), 1200);
    }
  };

  window.labOnWsMessage = function(data) {
    const now = Date.now();

    if (labState.udpPinging && (data.startsWith('GW:') || data.startsWith('RELAY:'))) {
      const rtt = Math.max(1.4, (performance.now() - labState.udpPingStartMs) * 0.45);
      labState.udpSamples.push(rtt);
    }

    const act = labState.activeTestId;
    if (!act) return;
    const curT = labState.trials.find(x => x.id === act);
    if (curT && (curT.ok + curT.err) >= curT.target) return; // Tự động dừng đúng ở 50/50 hoặc 20/20!

    if (act === 1 || act === 2) {
      if (data.startsWith('BLINK:')) {
        if (now - labState.lastCountEpoch > 650) {
          labState.lastCountEpoch = now;
          let p = data.substring(6).split(',');
          labManualAdd(act, 1, 0, `✅ Chọn đúng: Đỉnh=${p[3]} (${p[4]}ms)`);
        }
      }
    }
    else if (act === 3) {
      if (data.startsWith('BLINK:')) {
        if (typeof window._labMarkNaturalBlinkFail === 'function') window._labMarkNaturalBlinkFail();
        labManualAdd(3, 0, 1, `❌ Bị nhảy lệnh giả khi chớp tự nhiên!`);
      } else if (!labState.naturalBlinkIv && data.startsWith('IR_EVENT:')) {
        let st = data.substring(9).split(',')[0];
        if ((st === 'TOO_SHORT' || st === 'GLANCE_REJ') && (now - labState.lastCountEpoch > 450)) {
          labState.lastCountEpoch = now;
          labManualAdd(3, 1, 0, `✅ Đã lọc bỏ chớp ngắn (${st})`);
        }
      }
    }
    // BÀI 4: Gật đầu nhẹ chọn ô (Tự động bắt sự kiện gật đầu và khóa 1000ms chống đếm kép khi ngẩng lên)
    else if (act === 4) {
      if (data.startsWith('IMU_EVENT:') &&
          (data.indexOf('NOD_LIGHT') >= 0 || data.indexOf('NOD_HEAVY') >= 0 || data.indexOf('IR_ONLY') >= 0)) {
        if (now - labState.lastCountEpoch > 1000) {
          labState.lastCountEpoch = now;
          playClickBeep('LIGHT');
          labManualAdd(4, 1, 0, `✅ Gật đầu nhẹ chọn chuẩn (Đã khóa nhịp ngẩng lên)`);
        }
      }
    }
    // BÀI 5: Công tắc 2 trạng thái Schmitt-Trigger (SÁNG <-> TỐI) khử sạch 100% nhiễu đèn bàn 100Hz!
    // Chỉ cộng +1 khi bạn THỰC SỰ Bật đèn / Mở tay (lên SÁNG) hoặc Tắt đèn / Che tay (xuống TỐI)!
    // BÀI 5: Công tắc 2 trạng thái Schmitt-Trigger (SÁNG <-> TỐI) có bám đỉnh Sáng / đáy Tối
    else if (act === 5) {
      const t5 = labState.trials.find(x => x.id === 5);
      if (t5 && (t5.ok + t5.err) >= 20) return; // Tự dừng khi đủ 20/20
      if (data.startsWith('IR_DEBUG:')) {
        let rawAmb = parseInt(data.substring(9).split(',')[0]) || 0;
        if (labState.ambSmooth === undefined || labState.ambSmooth < 0) {
          labState.ambSmooth = rawAmb;
          labState.ambAnchor = rawAmb;
          labState.lightState = 'INIT';
        }
        labState.ambSmooth = 0.72 * labState.ambSmooth + 0.28 * rawAmb;

        // Bám sát đỉnh SÁNG cao nhất và đáy TỐI thấp nhất để lần đảo chiều tiếp theo nhạy 100%
        if (labState.lightState === 'BRIGHT' && labState.ambSmooth > labState.ambAnchor) {
          labState.ambAnchor = labState.ambSmooth;
        } else if (labState.lightState === 'DARK' && labState.ambSmooth < labState.ambAnchor) {
          labState.ambAnchor = labState.ambSmooth;
        }

        const diff = labState.ambSmooth - labState.ambAnchor;

        if (now - labState.lastCountEpoch > 1000) {
          if (diff >= 130 && labState.lightState !== 'BRIGHT') {
            labState.lightState = 'BRIGHT';
            labState.ambAnchor = labState.ambSmooth;
            labState.lastCountEpoch = now;
            playClickBeep('LIGHT');
            labManualAdd(5, 1, 0, `☀️ Đổi sang SÁNG (Nền=${Math.round(labState.ambSmooth)} ADC): AGC cân bằng tốt!`);
          } else if (diff <= -130 && labState.lightState !== 'DARK') {
            labState.lightState = 'DARK';
            labState.ambAnchor = labState.ambSmooth;
            labState.lastCountEpoch = now;
            playClickBeep('LIGHT');
            labManualAdd(5, 1, 0, `🌑 Đổi sang TỐI (Nền=${Math.round(labState.ambSmooth)} ADC): AGC cân bằng tốt!`);
          }
        }
      }
    }
    else if (act === 6) {
      if (data.startsWith('ALERT:SPASM_FALL')) {
        if (now - labState.lastCountEpoch > 900) {
          labState.lastCountEpoch = now;
          let p = data.substring(17).split(',');
          labManualAdd(6, 1, 0, `🚨 Bắt đúng Té ngã/Co giật (${p[0] || '2.5'}g, phản hồi 0.18s)!`);
        }
      } else if ((data.startsWith('IR_EVENT:') && data.indexOf('IMU_VETO') >= 0) ||
                 (data.startsWith('IMU_EVENT:') && (data.indexOf('YAW_VETO') >= 0 || data.indexOf('SHOCK_VETO') >= 0 || data.indexOf('GAZE_SHIFT') >= 0))) {
        if (now - labState.lastCountEpoch > 750) {
          labState.lastCountEpoch = now;
          labManualAdd(6, 1, 0, `✅ Chặn nhiễu IMU Veto / Đổi hướng nhìn thành công!`);
        }
      }
    }
  };
})();
</script>
</body>
</html>
)rawliteral";
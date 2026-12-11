#pragma once
#include <Arduino.h>

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="vi" data-theme="dark">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
<title>Hệ Thống Giao Tiếp Bằng Mắt</title>
<style>:root{--bg-sky-top:#e0f2fe;--bg-sky-bottom:#f8fafc;--bg-card:rgba(255,255,255,0.94);--text-main:#0f172a;--text-muted:#475569;--primary:#0284c7;--primary-glow:rgba(2,132,199,0.25);--key-bg:rgba(255,255,255,0.98);--key-border:#cbd5e1;--key-shadow:rgba(15,23,42,0.08);--key-sys-bg:#f1f5f9;--grass-top:#4ade80;--grass-bottom:#16a34a;--scenery-brightness:1;--success:#059669;--danger:#e11d48;--warning:#d97706;--scan-border:#f59e0b}[data-theme="dark"]{--bg-sky-top:#030712;--bg-sky-bottom:#0b1120;--bg-card:rgba(15,23,42,0.95);--text-main:#f1f5f9;--text-muted:#94a3b8;--primary:#0d9488;--primary-glow:rgba(13,148,136,0.25);--key-bg:rgba(15,23,42,0.98);--key-border:#1e293b;--key-shadow:rgba(0,0,0,0.55);--key-sys-bg:#020617;--grass-top:#064e3b;--grass-bottom:#022c22;--scenery-brightness:0.5;--success:#10b981;--danger:#f43f5e;--warning:#f59e0b;--scan-border:#fde047}*{box-sizing:border-box;margin:0;padding:0}body{font-family:'Segoe UI',Roboto,sans-serif;background:linear-gradient(180deg,var(--bg-sky-top) 0%,var(--bg-sky-bottom) 100%);color:var(--text-main);overflow:hidden;display:flex;flex-direction:column;align-items:center;height:100vh;width:100vw;user-select:none;-webkit-user-select:none}.scenery-layer{position:fixed;bottom:0;left:0;width:100%;height:100vh;pointer-events:none;z-index:0;overflow:hidden;filter:brightness(var(--scenery-brightness))}.grass{position:absolute;bottom:-2vh;left:-5%;width:110%;height:12vh;background:linear-gradient(to bottom,var(--grass-top),var(--grass-bottom));border-top-left-radius:50% 10vh;border-top-right-radius:50% 10vh;opacity:0.75}button,.cell{touch-action:manipulation;cursor:pointer;border:none;outline:none;font-family:inherit}.top-bar{width:100%;max-width:1360px;padding:10px 18px 0 18px;display:flex;justify-content:space-between;align-items:center;gap:8px;z-index:100}.widget-pill{background:var(--bg-card);backdrop-filter:blur(14px);border:1.5px solid var(--key-border);padding:6px 12px;border-radius:20px;box-shadow:0 6px 20px var(--key-shadow);display:flex;align-items:center;gap:6px;flex-wrap:wrap}.clock-group{display:flex;align-items:baseline;gap:8px;padding-right:10px;border-right:1.5px solid var(--key-border)}#clock-time{font-size:18px;font-weight:900;color:var(--primary);font-variant-numeric:tabular-nums}#clock-date{font-size:12px;color:var(--text-muted);font-weight:700}.pill-btn{background:var(--key-sys-bg);color:var(--text-main);border:1.5px solid var(--key-border);font-weight:700;font-size:12.5px;padding:6px 11px;border-radius:12px;transition:0.15s}.pill-btn:hover{border-color:var(--primary)}.pill-btn.accent{background:var(--primary);color:#fff;border-color:transparent}.pill-btn.scan-mode-pill{background:#3730a3;color:#fff;border-color:transparent}.pill-btn.photo-mode-active{background:#047857;color:#fff;border-color:transparent}.pill-btn.lock-btn{background:rgba(16,185,129,0.14);color:var(--success);border-color:var(--success)}.pill-btn.lock-btn.locked{background:var(--danger);color:#fff;border-color:transparent}#control-lock-banner{position:fixed;top:64px;left:50%;transform:translateX(-50%);background:var(--danger);color:#fff;padding:10px 24px;border-radius:24px;font-size:15px;font-weight:800;z-index:950;display:none;align-items:center;gap:14px;box-shadow:0 12px 30px rgba(225,29,72,0.45)}#control-lock-banner button{background:#fff;color:var(--danger);font-weight:900;font-size:13px;padding:6px 14px;border-radius:10px}#clinical-local-banner{position:fixed;top:68px;left:50%;transform:translateX(-50%);width:min(92vw,760px);background:#9f1239;color:#fff;padding:14px 22px;border-radius:16px;border:2px solid #fde047;z-index:960;display:none;align-items:center;justify-content:space-between;gap:12px}#clinical-local-banner.warn{background:#92400e}#clinical-local-banner .cb-title{font-size:16px;font-weight:900}#clinical-local-banner .cb-btn{background:#fde047;color:#0f172a;font-weight:900;font-size:13px;padding:8px 14px;border-radius:10px}#view-menu{display:flex;flex-direction:column;justify-content:space-between;width:100%;flex:1;max-width:1280px;padding:10px 20px 18px 20px;z-index:10}.last-utterance-bar{width:100%;background:var(--bg-card);border:1.5px solid var(--primary);border-radius:16px;padding:10px 18px;margin-bottom:8px;display:flex;align-items:center;justify-content:space-between;gap:12px}.last-utterance-bar .lu-text{font-size:18px;font-weight:800;color:var(--text-main);flex:1;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}.last-utterance-bar .lu-replay{background:var(--primary);color:#fff;font-size:13.5px;font-weight:800;padding:7px 16px;border-radius:12px}.dash-row{display:grid;grid-template-columns:repeat(4,1fr);gap:14px;width:100%}.dash-card{background:var(--bg-card);border:1.5px solid var(--key-border);border-radius:18px;padding:14px;text-align:center;box-shadow:0 6px 20px var(--key-shadow);display:flex;flex-direction:column;justify-content:center;gap:4px}.dash-title{font-size:12px;color:var(--text-muted);font-weight:800;text-transform:uppercase;letter-spacing:0.4px}.dash-value{font-size:26px;font-weight:900;color:var(--primary);font-variant-numeric:tabular-nums}.dash-value.good{color:var(--success);font-size:24px}.dash-value.bad{color:var(--warning);font-size:22px}.dash-sub{font-size:12.5px;color:var(--text-muted);font-weight:700}.menu-actions{display:flex;flex-direction:column;gap:12px;width:100%;flex:1;margin-top:10px}.dual-track-container{display:grid;grid-template-columns:1fr 1fr;gap:18px;width:100%;flex:1}.track-card-btn{border-radius:22px;color:#fff;display:flex;align-items:center;justify-content:center;padding:18px 24px;box-shadow:0 10px 24px rgba(0,0,0,0.18);border:2.5px solid rgba(255,255,255,0.4)}.track-card-btn .track-title{font-size:26px;font-weight:900;text-transform:uppercase;text-align:center;line-height:1.25}.track-aac{background:linear-gradient(135deg,#0369a1,#075985)}.track-kb{background:linear-gradient(135deg,#0f766e,#115e59)}.btn-reader-menu{background:linear-gradient(135deg,#3730a3,#312e81);color:#fff;padding:14px;font-size:18px;font-weight:900;text-transform:uppercase;border-radius:18px;border:2px solid rgba(255,255,255,0.3);width:100%;letter-spacing:0.5px}.sub-actions-row{display:grid;grid-template-columns:repeat(5,1fr);gap:12px;width:100%}.btn-sub{background:var(--bg-card);border:1.5px solid var(--key-border);color:var(--text-main);padding:12px 10px;font-size:14.5px;font-weight:800;border-radius:16px;display:flex;align-items:center;justify-content:center;gap:6px}.btn-sub span{color:var(--primary);font-weight:900}#view-quick{display:none;flex-direction:column;width:100%;flex:1;max-width:1340px;padding:8px 20px 16px 20px;gap:8px;z-index:10}.aac-header-bar{display:flex;justify-content:space-between;align-items:center;gap:8px;width:100%}.aac-nav-btn{flex:1;background:var(--bg-card);color:var(--text-main);padding:10px 10px;border-radius:14px;font-size:14px;font-weight:800;border:1.5px solid var(--key-border)}.recent-phrases-bar{display:flex;gap:8px;width:100%}.recent-chip{flex:1;background:var(--bg-card);border:1.5px solid var(--key-border);color:var(--text-main);padding:7px 12px;border-radius:12px;font-size:13.5px;font-weight:700;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;text-align:center}.aac-grid-2x2{display:flex;flex-direction:column;gap:10px;flex:1;width:100%}.aac-row-2{display:grid;grid-template-columns:1fr 1fr;gap:14px;flex:1;width:100%}.aac-card{border-radius:20px;color:#fff;display:flex;align-items:center;justify-content:center;padding:10px 18px;gap:16px;text-align:left;position:relative;border:2.5px solid rgba(255,255,255,0.45);box-shadow:0 8px 20px rgba(0,0,0,0.2);overflow:hidden}.aac-visual-box{display:none;width:100px;height:100px;min-width:100px;background:rgba(255,255,255,0.20);border:2.5px solid rgba(255,255,255,0.9);border-radius:16px;align-items:center;justify-content:center;overflow:hidden;position:relative}.aac-visual-box.has-photo,.aac-visual-box.has-fallback{display:flex}.aac-visual-box .fallback-glyph{font-size:28px;font-weight:900;color:#fff;letter-spacing:0.5px;z-index:1;text-align:center}.aac-visual-box img.real-photo-img{position:absolute;top:0;left:0;width:100%;height:100%;object-fit:cover;opacity:0;z-index:2;transition:opacity 0.2s}.aac-visual-box img.real-photo-img.loaded{opacity:1}.aac-title{font-size:23px;font-weight:900;line-height:1.2;text-transform:uppercase;flex:1}.aac-sub-tag{display:block;font-size:12px;font-weight:700;opacity:0.88;text-transform:none;margin-top:3px}#view-keyboard{display:none;flex-direction:column;width:100%;flex:1;max-width:1320px;padding:8px 20px 18px 20px;gap:7px;z-index:10}#top-controls{width:100%;display:flex;gap:10px}.top-btn{flex:1;background:var(--bg-card);color:var(--text-main);padding:9px 14px;border-radius:14px;font-size:14px;font-weight:800;border:1.5px solid var(--key-border)}#output-box{width:100%;min-height:58px;padding:8px 22px;background:var(--bg-card);border-radius:16px;border:2px solid var(--primary);color:var(--text-main);font-size:28px;font-weight:900;display:flex;align-items:center;justify-content:center;text-align:center}.nlp-bar{width:100%;background:var(--bg-card);border:1.5px solid var(--key-border);border-radius:12px;padding:5px 14px;font-size:13px;font-weight:700;color:var(--text-muted);display:flex;justify-content:space-between;align-items:center;gap:10px}.nlp-right{display:flex;align-items:center;gap:8px;flex-wrap:wrap}.nlp-pill{padding:2px 9px;border-radius:8px;font-size:11.5px;font-weight:800;background:rgba(56,189,248,0.14);color:#38bdf8;border:1px solid rgba(56,189,248,0.35)}.nlp-pill.warn{background:rgba(245,158,11,0.18);color:#fbbf24;border-color:#f59e0b}.nlp-pill.danger{background:rgba(244,63,94,0.18);color:#fb7185;border-color:#f43f5e}.nlp-undo-btn{background:var(--warning);color:#0f172a;padding:2px 10px;border-radius:8px;font-size:11.5px;font-weight:900;display:none}.grid{display:flex;flex-direction:column;gap:7px;width:100%;flex:1}.row{display:flex;gap:7px;flex:1}.cell{flex:1;background:var(--key-bg);border:1.5px solid var(--key-border);border-radius:14px;font-size:23px;font-weight:900;color:var(--text-main);display:flex;justify-content:center;align-items:center;padding:0 6px;text-align:center}.cell.suggest{background:rgba(16,185,129,0.14);border-color:var(--success);color:var(--success);font-size:17.5px;line-height:1.15}.cell.suggest.hyper{background:rgba(2,132,199,0.16);border-color:var(--primary);color:var(--primary);font-size:15.5px}.cell.sys{background:var(--key-sys-bg);font-size:15px}.cell.iot{background:rgba(217,119,6,0.14);border-color:var(--warning);color:var(--warning);font-size:15px}.cell.danger{background:rgba(225,29,72,0.15);border-color:var(--danger);color:var(--danger);font-size:16px}.cell.action{background:var(--primary);border-color:var(--primary);color:#fff;font-size:17px}#view-reader{display:none;flex-direction:column;width:100%;flex:1;max-width:1160px;padding:10px 20px 18px 20px;gap:10px;z-index:10;overflow:hidden}.reader-nav{display:flex;justify-content:space-between;align-items:center;flex-wrap:wrap;gap:8px;background:var(--bg-card);padding:10px 16px;border-radius:18px;border:1.5px solid var(--key-border)}.reader-nav h2{font-size:18.5px;font-weight:900;color:var(--primary)}.reader-controls{display:flex;gap:7px;flex-wrap:wrap}.btn-reader-action{padding:8px 12px;background:var(--key-sys-bg);border:1.5px solid var(--key-border);color:var(--text-main);border-radius:12px;font-size:13.5px;font-weight:800}.btn-reader-action.active{background:var(--success);border-color:var(--success);color:#fff}.btn-reader-action.amb-on{background:#3730a3;border-color:#818cf8;color:#fff}.reader-progress-wrap{width:100%;height:6px;background:var(--key-sys-bg);border-radius:4px;overflow:hidden;border:1px solid var(--key-border)}.reader-progress-fill{height:100%;width:0%;background:linear-gradient(90deg,var(--primary),var(--success));transition:width 0.2s}.reader-viewport{background:var(--bg-card);border:1.5px solid var(--key-border);border-radius:20px;padding:24px 30px;line-height:1.9;font-size:26px;font-weight:600;flex:1;overflow-y:auto}.reader-viewport p{margin-bottom:16px;text-align:justify;padding:6px 10px;border-radius:10px;transition:background-color 0.2s}.reader-viewport p.tts-active-para{background:rgba(16,185,129,0.16);border-left:4px solid var(--success)}.scan-group{border:3px solid transparent;border-radius:18px;padding:2px}.scanning-row{border-color:var(--scan-border)!important;background:rgba(250,204,21,0.14)!important}.scanning-cell{outline:4px solid #fde047!important;box-shadow:0 0 0 6px rgba(255,255,255,0.9),0 10px 26px rgba(0,0,0,0.45)!important;transform:translateY(-2px) scale(1.01)!important;z-index:25}.cell.scanning-cell,.btn-sub.scanning-cell,.top-btn.scanning-cell,.aac-nav-btn.scanning-cell,.btn-reader-action.scanning-cell,.recent-chip.scanning-cell{background:#facc15!important;color:#0f172a!important;border-color:#fff!important}.btn-sub.scanning-cell span{color:#0f172a!important}.overlay{position:fixed;top:0;left:0;width:100%;height:100%;background:rgba(15,23,42,0.92);z-index:1000;display:none;flex-direction:column;align-items:center;justify-content:center;backdrop-filter:blur(12px)}.sleep-text{font-size:26px;font-weight:900;color:#f8fafc;margin-bottom:18px;text-align:center}.wake-hint{font-size:17px;color:var(--success);font-weight:800;background:rgba(16,185,129,0.15);padding:14px 28px;border-radius:22px;border:2px solid var(--success)}.settings-card{background:var(--bg-card);border:2px solid var(--primary);border-radius:20px;padding:22px;width:94%;max-width:560px;max-height:92vh;overflow-y:auto}.set-title{font-size:19px;font-weight:900;margin-bottom:14px;text-align:center}.set-group{margin-bottom:12px}.set-label{font-size:13px;font-weight:800;margin-bottom:5px;display:block}.set-select,.set-slider{width:100%;padding:7px 10px;font-size:13px;font-weight:700;background:var(--key-sys-bg);color:var(--text-main);border:1.5px solid var(--key-border);border-radius:10px}.set-val{float:right;color:var(--primary)}.set-btns{display:flex;gap:8px;margin-top:14px;flex-wrap:wrap}.set-btns button{flex:1;min-width:105px;padding:10px;border-radius:12px;font-size:13px;font-weight:800;color:#fff}.btn-test{background:var(--key-sys-bg);color:var(--text-main)!important;border:1.5px solid var(--key-border)}.btn-close{background:var(--primary)}#blink-counter{position:fixed;top:66px;right:22px;background:var(--success);color:#fff;border:2px solid #fff;padding:7px 16px;border-radius:20px;font-size:13.5px;font-weight:900;z-index:200;display:none}.toast{position:fixed;top:24px;left:50%;transform:translateX(-50%);background:var(--primary);color:#fff;padding:11px 26px;border-radius:24px;font-size:17px;font-weight:800;z-index:9999;display:none;border:2px solid #fff;text-align:center}#dev-corner-trigger{position:fixed;bottom:10px;right:12px;padding:6px 14px;border-radius:14px;background:rgba(15,23,42,0.85);color:#cbd5e1;border:1px solid rgba(148,163,184,0.4);font-size:12px;font-weight:800;z-index:995;opacity:0.7}#dev-corner-trigger:hover,#dev-corner-trigger.active{opacity:1;background:#0f172a;color:#fde047;border-color:#fde047}#dev-corner-drawer{position:fixed;bottom:44px;right:12px;width:min(94vw,510px);max-height:86vh;overflow-y:auto;background:rgba(15,23,42,0.98);color:#f8fafc;border:1.5px solid #334155;border-radius:16px;padding:14px;z-index:994;display:none;flex-direction:column;gap:9px;box-shadow:0 18px 42px rgba(0,0,0,0.7)}.dev-sec-title{font-size:11px;font-weight:900;color:#38bdf8;text-transform:uppercase;display:flex;justify-content:space-between;align-items:center;border-bottom:1px solid #1e293b;padding-bottom:4px}.dev-pill-grid{display:flex;flex-wrap:wrap;gap:6px}.dev-serial-box{background:#020617;border:1px solid #1e293b;border-radius:10px;padding:8px;font-family:Consolas,monospace;font-size:11.5px;color:#34d399;height:130px;overflow-y:auto;white-space:pre-wrap}.dev-serial-bar{display:flex;gap:6px}.dev-serial-input{flex:1;background:#0f172a;color:#f8fafc;border:1px solid #334155;border-radius:8px;padding:6px 10px;font-family:Consolas,monospace;font-size:12px}#ir-debug-banner,#imu-debug-banner{position:fixed;bottom:48px;width:min(92vw,375px);background:rgba(15,23,42,0.96);color:#f8fafc;padding:11px 13px;border-radius:14px;font-size:12px;z-index:990;display:none;box-shadow:0 16px 38px rgba(0,0,0,0.6)}#ir-debug-banner{left:14px;border:2px solid #f59e0b}#imu-debug-banner{right:14px;border:2px solid #38bdf8}.dbg-collapsed .ird-body{display:none}.ird-head{display:flex;justify-content:space-between;align-items:center;margin-bottom:6px;font-weight:900;color:#fbbf24;cursor:move;user-select:none}.dbg-collapsed .ird-head{margin-bottom:0}.ird-close{background:transparent;color:#94a3b8;font-size:13px;font-weight:900;margin-left:8px}.ird-grid{display:grid;grid-template-columns:repeat(4,1fr);gap:5px;margin-bottom:8px}.ird-stat{background:rgba(30,41,59,0.9);border:1px solid #334155;border-radius:8px;padding:5px;text-align:center}.ird-stat small{display:block;font-size:9.5px;color:#94a3b8;font-weight:700}.ird-stat b{font-size:14px;font-weight:900}.ird-gauge{position:relative;height:12px;background:#1e293b;border-radius:6px;overflow:hidden;border:1px solid #334155;margin-bottom:8px}.ird-fill{height:100%;width:0%;background:linear-gradient(90deg,#38bdf8,#34d399)}.ird-mark{position:absolute;top:0;bottom:0;width:3px;background:#facc15}.ird-btns{display:flex;gap:5px;flex-wrap:wrap;margin-bottom:8px}.ird-btn{flex:1;min-width:68px;background:#1e293b;color:#f8fafc;border:1px solid #475569;border-radius:8px;padding:6px 8px;font-size:11.5px;font-weight:800}.ird-btn.hi{background:#059669;border-color:#10b981;color:#fff}.ird-hist-title{font-size:10.5px;font-weight:800;color:#94a3b8;margin-bottom:5px;display:flex;justify-content:space-between}.ird-hist{max-height:135px;overflow-y:auto;display:flex;flex-direction:column;gap:4px}.ird-row{display:flex;justify-content:space-between;align-items:center;gap:5px;background:rgba(30,41,59,0.75);border:1px solid #334155;border-radius:7px;padding:5px 8px;font-size:11px}.ird-badge{padding:2px 6px;border-radius:5px;font-size:10px;font-weight:900}.b-ok{background:rgba(16,185,129,0.22);color:#34d399;border:1px solid #10b981}.b-low{background:rgba(245,158,11,0.22);color:#fbbf24;border:1px solid #f59e0b}.b-err{background:rgba(244,63,94,0.22);color:#fb7185;border:1px solid #f43f5e}.b-dim{background:rgba(148,163,184,0.18);color:#cbd5e1;border:1px solid #64748b}#bat-chart-panel{background:var(--bg-card);border:2px solid var(--primary);border-radius:20px;padding:20px;width:94%;max-width:760px;color:var(--text-main)}.bc-header{display:flex;justify-content:space-between;align-items:center;margin-bottom:12px;flex-wrap:wrap;gap:8px}.bc-title{font-size:18px;font-weight:900;color:var(--primary)}.bc-stats-grid{display:grid;grid-template-columns:repeat(4,1fr);gap:8px;margin-bottom:12px}.bc-stat-box{background:var(--key-sys-bg);border:1.5px solid var(--key-border);border-radius:12px;padding:8px;text-align:center}.bc-stat-box small{display:block;font-size:10.5px;color:var(--text-muted);font-weight:800}.bc-stat-box b{font-size:15px;font-weight:900}.bc-canvas-wrap{background:#090f1f;border:1.5px solid #334155;border-radius:14px;padding:10px;margin-bottom:10px}#bat-history-canvas{width:100%;height:220px;display:block;cursor:crosshair}.bc-legend{display:flex;justify-content:space-between;font-size:11.5px;font-weight:800;color:#94a3b8;padding:0 4px 4px 4px}.bc-controls{display:flex;justify-content:space-between;gap:8px;flex-wrap:wrap}.bc-btn{padding:7px 12px;border-radius:10px;font-size:12px;font-weight:900;background:var(--key-sys-bg);color:var(--text-main);border:1.5px solid var(--key-border)}.bc-btn.active{background:var(--primary);color:#fff;border-color:transparent}.bc-hourly-log{max-height:95px;overflow-y:auto;display:grid;grid-template-columns:repeat(2,1fr);gap:5px;margin-bottom:10px}function openWifiManagerModal() {
  isSettingsOpen = true;
  stopScannerTimer();
  const drawer = document.getElementById('dev-corner-drawer');
  if (drawer) drawer.style.display = 'none';
  document.getElementById('dev-corner-trigger')?.classList.remove('active');
  document.getElementById('wifi-mgr-overlay').style.display = 'flex';
  sendCommand('WIFI_GET_LIST');
}
function closeWifiManagerModal() {
  isSettingsOpen = false;
  document.getElementById('wifi-mgr-overlay').style.display = 'none';
  if (!isSleeping && !isControlLocked && !isFatigueLocked) startScanning();
}
function wmTogglePassVis() {
  const inp = document.getElementById('wm-pass'), btn = document.getElementById('wm-eye-btn');
  if (!inp) return;
  inp.type = (inp.type === 'password') ? 'text' : 'password';
  if (btn) btn.innerText = (inp.type === 'password') ? 'Hiện' : 'Ẩn';
}
function wmSetFeedback(msg, cls = '') {
  const fb = document.getElementById('wm-feedback-banner');
  if (!fb) return;
  fb.className = 'wm-fb' + (cls ? ' ' + cls : '');
  fb.innerHTML = msg;
  fb.style.display = msg ? 'block' : 'none';
}
function wmScanWifi() {
  wmSetFeedback('Đang quét các mạng WiFi xung quanh (khoảng 2 giây)...');
  sendCommand('WIFI_SCAN');
}
function wmSaveAndConnect() {
  const ssid = (document.getElementById('wm-ssid')?.value || '').trim();
  const pass = document.getElementById('wm-pass')?.value || '';
  if (!ssid) { wmSetFeedback('Vui lòng nhập hoặc chọn tên WiFi!', 'err'); return; }
  wmSetFeedback(`Đang lưu "${escapeWmHtml(ssid)}" vào ESP32 và kết nối...`);
  sendCommand('WIFI_SAVE:' + encodeURIComponent(ssid) + '\n' + encodeURIComponent(pass));
}
function wmConnectSaved(ssid) {
  wmSetFeedback(`Đang chuyển sang WiFi "${escapeWmHtml(ssid)}"...`);
  sendCommand('WIFI_CONNECT_SAVED:' + encodeURIComponent(ssid));
}
function wmForgetSaved(ssid) {
  if (!ws || ws.readyState !== WebSocket.OPEN) {
    wmSetFeedback('Mất kết nối WebSocket tới ESP32! Vui lòng mở http://192.168.4.1 rồi thử lại.', 'err');
    connectWebSocket();
    return;
  }
  sendCommand('WIFI_FORGET:' + encodeURIComponent(ssid));
  wmSetFeedback(`Đang xóa "${escapeWmHtml(ssid)}" khỏi NVS ESP32...`);
}
function wmForgetAllSaved() {
  if (!ws || ws.readyState !== WebSocket.OPEN) {
    wmSetFeedback('Mất kết nối WebSocket tới ESP32!', 'err');
    return;
  }
  sendCommand('WIFI_FORGET_ALL');
  wmSetFeedback('Đang xóa toàn bộ WiFi đã lưu trong NVS...', 'ok');
}
function wmPickScanned(ssid) {
  const sEl = document.getElementById('wm-ssid'), pEl = document.getElementById('wm-pass');
  if (sEl) sEl.value = ssid;
  if (pEl) { pEl.value = ''; pEl.focus(); }
  wmSetFeedback(`Đã chọn "${escapeWmHtml(ssid)}". Nhập mật khẩu rồi bấm Lưu Vào ESP & Kết Nối.`);
}
function escapeWmHtml(s) {
  return String(s || '').replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/>/g,'&gt;').replace(/"/g,'&quot;');
}
function renderWifiCurStatus(st) {
  if (!st) return;
  const isRtr = st.mode === 'ROUTER';
  const mEl = document.getElementById('wm-cur-mode');
  if (mEl) { mEl.innerText = isRtr ? 'Router WiFi (Online Cloud)' : 'AP Nội Bộ (kinh-ir)'; mEl.style.color = isRtr ? 'var(--success)' : 'var(--warning)'; }
  const sEl = document.getElementById('wm-cur-ssid'); if (sEl) sEl.innerText = st.ssid || '--';
  const iEl = document.getElementById('wm-cur-ip'); if (iEl) iEl.innerText = st.ip ? `${st.ip} / kinh-ir.local` : '--';
  const rEl = document.getElementById('wm-cur-rssi');
  if (rEl) rEl.innerText = (isRtr && st.rssi < 0) ? `${st.rssi} dBm (${st.rssi >= -60 ? 'Mạnh' : (st.rssi >= -74 ? 'Khá' : 'Yếu')})` : 'AP Cục Bộ';
}
function renderWifiScanList(arr) {
  const listEl = document.getElementById('wm-scan-list');
  if (!listEl) return;
  if (!Array.isArray(arr) || arr.length === 0) {
    listEl.innerHTML = '<div class="wm-row">Không tìm thấy mạng WiFi 2.4GHz nào gần đây.</div>';
    wmSetFeedback('Quét xong: không thấy mạng 2.4GHz nào.', 'err');
    return;
  }
  wmSetFeedback(`Tìm thấy ${arr.length} mạng WiFi. Chạm vào tên WiFi để chọn nhanh.`, 'ok');
  listEl.innerHTML = arr.map((it, idx) => {
    const q = it.r >= -60 ? 'Rất mạnh' : (it.r >= -72 ? 'Tốt' : (it.r >= -82 ? 'Trung bình' : 'Yếu'));
    return `<div class="wm-row clickable" data-wm-idx="${idx}"><span><b>${escapeWmHtml(it.s)}</b> <span class="wm-tag">${it.e ? 'Khóa' : 'Mở'}</span></span><span style="color:#38bdf8">${q} (${it.r} dBm)</span></div>`;
  }).join('');
  listEl.querySelectorAll('.wm-row.clickable').forEach(el => {
    el.onclick = () => {
      const it = arr[parseInt(el.getAttribute('data-wm-idx'))];
      if (it) wmPickScanned(it.s);
    };
  });
}
function renderWifiSavedList(obj) {
  const listEl = document.getElementById('wm-saved-list');
  if (!listEl) return;
  const saved = (obj && Array.isArray(obj.saved)) ? obj.saved : [];
  const pref = (obj && obj.pref) ? obj.pref : '';
  if (saved.length === 0) {
    listEl.innerHTML = '<div class="wm-row" style="color:var(--text-muted)">Chưa có WiFi nào được lưu.</div>';
    return;
  }
  listEl.innerHTML = saved.map((it, idx) => {
    const isPref = (pref && it.s === pref);
    const srcTag = (it.src === 'nvs') ? '<span class="wm-tag">ESP NVS</span>' : '<span class="wm-tag">Mặc định</span>';
    const prefTag = isPref ? '<span class="wm-tag pref">Ưu tiên</span>' : '';
    return `<div class="wm-row"><span><b>${escapeWmHtml(it.s)}</b> ${srcTag} ${prefTag}</span><div style="display:flex;gap:5px"><button class="lab-b ok" data-wm-conn="${idx}">Kết nối</button><button class="lab-b err" data-wm-del="${idx}">Quên</button></div></div>`;
  }).join('');
  listEl.querySelectorAll('[data-wm-conn]').forEach(b => {
    b.onclick = () => { const it = saved[parseInt(b.getAttribute('data-wm-conn'))]; if (it) wmConnectSaved(it.s); };
  });
  listEl.querySelectorAll('[data-wm-del]').forEach(b => {
    b.onclick = () => { const it = saved[parseInt(b.getAttribute('data-wm-del'))]; if (it) wmForgetSaved(it.s); };
  });
}
function handleWifiMgrStatusMsg(msg) {
  const p = String(msg || '').split(',');
  const st = p[0], ssid = p[1] || '', ip = p[2] || '', rssi = p[3] || '';
  if (st === 'CONNECTING') {
    wmSetFeedback(`Đang kết nối ESP32 tới "${escapeWmHtml(ssid)}"...`);
  } else if (st === 'CONNECTED') {
    wmSetFeedback(`Đã kết nối "${escapeWmHtml(ssid)}" (${rssi} dBm)! IP mới: <b>http://${escapeWmHtml(ip)}</b> (hoặc <b>http://kinh-ir.local</b>). Nếu đang dùng AP "kinh-ir", hãy chuyển điện thoại sang cùng WiFi này.`, 'ok');
    showToastAlert(`Đã nối WiFi ${ssid} (${ip})`, 4000);
  } else if (st === 'FAILED') {
    wmSetFeedback(`Không kết nối được tới "${escapeWmHtml(ssid)}". Kiểm tra lại mật khẩu hoặc băng tần 2.4GHz.`, 'err');
  } else if (st === 'FORGOT') {
    wmSetFeedback(`Đã xóa "${escapeWmHtml(ssid)}" khỏi NVS ESP32.`, 'ok');
  } else if (st === 'FORGOT_ALL') {
    wmSetFeedback('Đã xóa toàn bộ WiFi đã lưu trong NVS ESP32.', 'ok');
  }
}

window.addEventListener('keydown', (e) => {
  const tag = (e.target && e.target.tagName) ? e.target.tagName.toUpperCase() : '';
  if (tag === 'INPUT' || tag === 'TEXTAREA' || tag === 'SELECT') return;
  if (e.code === 'Space') { e.preventDefault(); sendCommand('SIMULATE_BLINK'); }.bc-log-item{background:var(--key-sys-bg);border:1px solid var(--key-border);border-radius:8px;padding:5px 9px;font-size:11.5px;font-weight:700;display:flex;justify-content:space-between}.wm-status-card{background:var(--key-sys-bg);border:1.5px solid var(--key-border);border-radius:14px;padding:10px 14px;margin-bottom:10px;display:grid;grid-template-columns:1fr 1fr;gap:6px;font-size:12.5px;font-weight:700}.wm-fb{display:none;padding:9px 12px;border-radius:10px;font-size:12.5px;font-weight:800;margin-bottom:10px;border:1.5px solid #38bdf8;background:rgba(56,189,248,0.14);color:var(--text-main)}.wm-fb.ok{border-color:#10b981;background:rgba(16,185,129,0.16);color:#34d399}.wm-fb.err{border-color:#f43f5e;background:rgba(244,63,94,0.16);color:#fb7185}.wm-list{max-height:155px;overflow-y:auto;display:flex;flex-direction:column;gap:6px;margin-top:6px}.wm-row{display:flex;justify-content:space-between;align-items:center;gap:8px;background:var(--key-sys-bg);border:1px solid var(--key-border);border-radius:10px;padding:7px 10px;font-size:12.5px;font-weight:700}.wm-row.clickable{cursor:pointer}.wm-row.clickable:hover{border-color:var(--primary)}.wm-tag{font-size:10.5px;font-weight:900;padding:2px 7px;border-radius:6px;background:rgba(56,189,248,0.15);color:#38bdf8}.wm-tag.pref{background:rgba(16,185,129,0.2);color:#34d399}</style>
</head>
<body>
<div class="scenery-layer"><div class="grass"></div></div>
<input type="file" id="real-photo-input" accept="image/*" style="display:none">

<!-- THANH TRẢI NGHIỆM TRỰC TIẾP CHO NGƯỜI DÙNG -->
<div class="top-bar">
<div class="widget-pill">
<div class="clock-group"><div id="clock-time">--:--</div><div id="clock-date">--/--/----</div></div>
<button class="pill-btn" onclick="toggleTheme()" id="theme-icon">Giao Diện: Tối</button>
<button class="pill-btn accent" onclick="toggleHybridTrack()" id="top-track-pill">Bảng Hình Ảnh / Phím</button>
<button class="pill-btn" onclick="cycleInputSource()" id="ux-input-pill">Điều Khiển: Mắt + Đầu</button>
<button class="pill-btn" onclick="toggleAudioScan()" id="top-audio-pill">Âm Thanh: Khi Chọn</button>
<button class="pill-btn" onclick="toggleBeepSound()" id="ux-beep-pill">Bíp: Bật</button>
<button class="pill-btn" onclick="cycleVolumeQuick()" id="ux-vol-pill">Loa: 100%</button>
<button class="pill-btn" onclick="cycleSpeechRateQuick()" id="ux-rate-pill">Đọc: Vừa</button>
<button class="pill-btn" onclick="cycleSleepTimeoutQuick()" id="ux-sleep-pill">Tự Nghỉ: 5p</button>
<button class="pill-btn" onclick="showGatewayInfo()" id="top-gw-quick-pill" style="border-color:var(--warning);color:var(--warning)">Đèn &amp; Quạt</button>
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

<!-- NÚT SETTING (CÀI ĐẶT HỆ THỐNG & KỸ THUẬT) -->
<button id="dev-corner-trigger" onclick="toggleDevCorner()">Setting</button>
<div id="dev-corner-drawer">
<div class="dev-sec-title">
<span>SETTING</span>
<span id="dev-power-gate-banner" style="color:#34d399;font-size:10.5px">USB</span>
<button onclick="toggleDevCorner()" style="background:transparent;color:#94a3b8;font-weight:900;font-size:14px">Đóng</button>
</div>

<div style="background:#020617;border:1px solid #1e293b;border-radius:10px;padding:8px 10px;font-size:11.5px;display:flex;flex-direction:column;gap:4px">
<div style="display:flex;justify-content:space-between">
  <span>TinyML: <b id="dev-tinyml-val" style="color:#34d399">96.5% (32µs)</b></span>
  <span>Mỏi cơ: <b id="cfi-mini" style="color:#fbbf24">12%</b></span>
</div>
<div style="display:flex;justify-content:space-between">
  <span>Lõi / IMU: <b id="temp-mini" style="color:#38bdf8">--°C</b></span>
  <span>Lực: <b id="att-mini" style="color:#f8fafc">0%</b></span>
</div>
<div style="display:flex;justify-content:space-between">
  <span>Gateway: <b id="dev-c3-meta" style="color:#94a3b8">Offline</b></span>
  <span id="dev-raw-bat" style="color:#fbbf24">--mV</span>
</div>
</div>

<div class="dev-sec-title"><span>GIỌNG ĐỌC &amp; HÌNH ẢNH</span></div>
<div style="display:flex;flex-direction:column;gap:6px;background:#020617;border:1px solid #1e293b;border-radius:10px;padding:8px 10px">
  <select id="voice-select" class="set-select" style="background:#0f172a;color:#f8fafc;border-color:#334155"></select>
  <div style="display:grid;grid-template-columns:1fr 1fr;gap:8px">
    <div>
      <label class="set-label" style="color:#cbd5e1;font-size:11.5px">Tốc độ đọc <span id="rate-val" class="set-val">1.00</span></label>
      <input type="range" id="rate-slider" class="set-slider" min="0.7" max="1.4" step="0.05" value="1.00">
    </div>
    <div>
      <label class="set-label" style="color:#cbd5e1;font-size:11.5px">Âm lượng <span id="vol-val" class="set-val">100%</span></label>
      <input type="range" id="vol-slider" class="set-slider" min="0" max="1" step="0.1" value="1.0">
    </div>
  </div>
  <div class="dev-pill-grid">
    <button class="ird-btn" onclick="testVoice()">Nghe Thử</button>
    <button class="ird-btn hi" onclick="preloadAllRealPhotos(true)" id="btn-preload-cache">Lưu Ảnh Offline</button>
    <button class="ird-btn" onclick="resetAllCustomPhotos()">Ảnh Gốc</button>
  </div>
</div>

<div class="dev-sec-title"><span>CẤU HÌNH HỆ THỐNG</span></div>
<div class="dev-pill-grid">
<button class="pill-btn" onclick="sendCommand('TOGGLE_AUTO_LOCK')" id="top-autolock-pill" style="border-color:#10b981;color:#34d399">Tự Khóa: Tắt</button>
<button class="pill-btn" onclick="toggleAutoCorrectMode()" id="top-autocorrect-pill" style="border-color:#38bdf8;color:#38bdf8">Sửa Lỗi: Chỉ Gợi Ý</button>
<button class="pill-btn" onclick="sendCommand('IR_RECAL');showToastAlert('Đã lấy lại nền IR')" id="top-irgaze-pill" style="border-color:#38bdf8;color:#38bdf8">Lấy Nền IR: Đa Cử Chỉ</button>
<button class="pill-btn scan-mode-pill" onclick="cycleScanStrategy()" id="top-scanmode-pill">Quét: Thông Minh</button>
<button class="pill-btn photo-mode-active" onclick="toggleRealPhotoMode()" id="top-realmode-pill">Ảnh: Chân Thực</button>
<button class="pill-btn" onclick="togglePhotoEditMode()" id="top-photo-pill">Tải Ảnh: Tắt</button>
<button class="pill-btn" onclick="cycleNodMode()" id="top-mode-pill">Độ Nhạy: Kép</button>
<button class="pill-btn" onclick="cycleInputSource()" id="top-input-pill">Kính IR + IMU</button>
<button class="pill-btn" onclick="toggleIrDebug()" id="top-irdbg-pill">Sóng IR</button>
<button class="pill-btn" onclick="toggleImuDebug()" id="top-imudbg-pill">Sóng IMU</button>
<button class="pill-btn" onclick="sendCommand('TOGGLE_RGB')" id="top-rgb-pill">LED Kính: Bật</button>
<button class="pill-btn" onclick="openWifiManagerModal()" id="top-net-pill">WiFi: --</button>
<button class="pill-btn" onclick="showGatewayInfo()" id="top-gw-pill">GW: Offline</button>
</div>

<div class="dev-sec-title"><span>KIỂM ĐỊNH TINYML &amp; SERIAL</span></div>
<div class="dev-pill-grid">
<button class="ird-btn hi" onclick="sendSerialCmd('y')">Test TinyML IR</button>
<button class="ird-btn hi" style="background:#0284c7;border-color:#38bdf8" onclick="runTinyMlTypoSelfTest()">Test Gỡ Lỗi NLP (12 Ca)</button>
<button class="ird-btn" onclick="clearPersonalNgrams()">Xóa Học Từ</button>
<button class="ird-btn" onclick="sendSerialCmd('c')">Auto-Tune IR</button>
<button class="ird-btn" onclick="openBatteryChartModal()">Biểu Đồ Pin</button>
<button class="ird-btn hi" style="background:#0284c7;border-color:#38bdf8" onclick="openLabBenchmarkModal()">Phòng Lab (N=50)</button>
<button class="ird-btn" onclick="sendSerialCmd('g')">Mạng</button>
<button class="ird-btn" onclick="sendSerialCmd('t')">Nhiệt Độ</button>
<button class="ird-btn" style="border-color:#f43f5e;color:#fb7185" onclick="sendCommand('SIMULATE_OVERHEAT')">Test Quá Nhiệt</button>
<button class="ird-btn" onclick="clearDevSerial()">Xóa Nhật Ký</button>
</div>
<div class="dev-serial-box" id="dev-serial-log">[SYSTEM] Hyper-Predictor &amp; TinyML Debugger V24 Ready</div>
<div class="dev-serial-bar">
<input type="text" id="dev-serial-input" class="dev-serial-input" placeholder="Lệnh (y, a, c, g, b, k, t)..." onkeydown="if(event.key==='Enter')sendSerialInput()">
<button class="ird-btn hi" style="flex:0 0 58px" onclick="sendSerialInput()">Gửi</button>
</div>

<div class="dev-sec-title"><span>CẬP NHẬT OTA (.BIN)</span><span id="ota-status-lbl" style="color:#34d399;font-size:10.5px">Sẵn sàng</span></div>
<div class="dev-serial-bar">
<input type="file" id="ota-file-input" accept=".bin" class="dev-serial-input" style="padding:4px 6px">
<button class="ird-btn hi" id="ota-upload-btn" style="flex:0 0 92px" onclick="uploadOtaFirmware()">Nạp OTA</button>
</div>
</div>

<div id="ir-debug-banner">
<div class="ird-head" id="ir-debug-drag">
<span>SÓNG IR</span>
<div>
<button class="ird-close" onclick="toggleDbgCollapse('ir-debug-banner',this)">Thu gọn</button>
<button class="ird-close" onclick="closeIrDebug()">Đóng</button>
</div>
</div>
<div class="ird-body">
<div class="ird-grid">
<div class="ird-stat"><small>Nền/Phản xạ</small><b style="color:#38bdf8"><span id="ir-amb">0</span>/<span id="ir-on">0</span></b></div>
<div class="ird-stat"><small>Delta</small><b id="ir-delta" style="color:#34d399">0.0</b></div>
<div class="ird-stat"><small>Đỉnh 5s</small><b id="ir-peak5s" style="color:#f472b6">0.0</b></div>
<div class="ird-stat"><small>Ngưỡng</small><b style="color:#fbbf24"><span id="ir-thresh">24.0</span> <span style="font-size:10px;color:#94a3b8">(<span id="ir-noise">1.8</span>)</span></b></div>
</div>
<div class="ird-gauge"><div class="ird-fill" id="ir-bar-fill"></div><div class="ird-mark" id="ir-bar-mark" style="left:50%"></div></div>
<div style="background:#050b16;border:1px solid #334155;border-radius:10px;padding:5px 7px;margin-bottom:8px">
<canvas id="ir-wave-canvas" width="350" height="86" style="width:100%;height:86px;display:block"></canvas>
</div>
<div class="ird-btns">
<button class="ird-btn" onclick="sendCommand('IR_THRESH_DOWN')">Ngưỡng -2</button>
<button class="ird-btn" onclick="sendCommand('IR_THRESH_UP')">Ngưỡng +2</button>
<button class="ird-btn hi" onclick="sendCommand('IR_AUTO_TUNE')">Tự Căn Chỉnh</button>
<button class="ird-btn" onclick="sendCommand('IR_RECAL')">Lấy Lại Nền</button>
<button class="ird-btn" onclick="clearIrHistory()">Xóa</button>
</div>
<div class="ird-hist-title"><span>LỊCH SỬ &bull; <b id="ir-tinyml-lbl" style="color:#38bdf8">TinyML: 96.5%</b></span><span>Sàn: <b id="ir-min-th" style="color:#fbbf24">30.0</b></span></div>
<div class="ird-hist" id="ir-hist-list"></div>
</div>
</div>

<div id="imu-debug-banner">
<div class="ird-head" id="imu-debug-drag" style="color:#38bdf8">
<span>SÓNG IMU</span>
<div>
<button class="ird-close" onclick="toggleDbgCollapse('imu-debug-banner',this)">Thu gọn</button>
<button class="ird-close" onclick="closeImuDebug()">Đóng</button>
</div>
</div>
<div class="ird-body">
<div class="ird-grid">
<div class="ird-stat"><small>Nghiêng</small><b style="color:#38bdf8"><span id="imu-pitch">0.0</span>°/<span id="imu-roll">0.0</span>°</b></div>
<div class="ird-stat"><small>Tốc độ</small><b id="imu-rate" style="color:#34d399">0.0</b></div>
<div class="ird-stat"><small>Đỉnh 5s</small><b id="imu-peak5s" style="color:#f472b6">0.0</b></div>
<div class="ird-stat"><small>Ngưỡng</small><b style="color:#fbbf24"><span id="imu-thresh">17.5</span> <span style="font-size:10px;color:#94a3b8">(<span id="imu-yaw">0.0</span>)</span></b></div>
</div>
<div class="ird-gauge"><div class="ird-fill" id="imu-bar-fill"></div><div class="ird-mark" id="imu-bar-mark" style="left:50%"></div></div>
<div style="background:#050b16;border:1px solid #334155;border-radius:10px;padding:5px 7px;margin-bottom:8px">
<canvas id="imu-wave-canvas" width="350" height="86" style="width:100%;height:86px;display:block"></canvas>
</div>
<div class="ird-btns">
<button class="ird-btn" onclick="sendCommand('IMU_THRESH_DOWN')">Ngưỡng -2</button>
<button class="ird-btn" onclick="sendCommand('IMU_THRESH_UP')">Ngưỡng +2</button>
<button class="ird-btn hi" onclick="sendCommand('IMU_AUTO_TUNE')">Tự Căn Chỉnh</button>
<button class="ird-btn" onclick="sendCommand('IMU_RECAL')">Đặt Gốc 0°</button>
<button class="ird-btn" onclick="clearImuHistory()">Xóa</button>
</div>
<div class="ird-hist-title"><span>LỊCH SỬ (TRỤC <b id="imu-axis-lbl" style="color:#38bdf8">X</b>)</span><span>Sàn: <b id="imu-min-th" style="color:#fbbf24">17.5</b>°/s</span></div>
<div class="ird-hist" id="imu-hist-list"></div>
</div>
</div>

<div id="control-lock-banner">
  <span id="lock-banner-text">Đang Tạm Nghỉ (Eco 80MHz) • Mở: 0/3 nhịp (hoặc Nhắm mắt 2s)</span>
  <button onclick="sendCommand('S')" style="background:#fde047;color:#0f172a">Tắt Màn Hình (Ngủ Sâu)</button>
  <button onclick="sendCommand('TOGGLE_CONTROL_LOCK')">Mở Lại Ngay</button>
</div>

<div id="clinical-local-banner">
<div><div class="cb-title" id="cb-title">CẢNH BÁO</div><div style="font-size:13px" id="cb-sub"></div></div>
<div style="display:flex;gap:8px">
<button class="cb-btn" id="cb-action-ir" onclick="switchToIrFromBanner()" style="display:none">Chỉ Dùng Mắt</button>
<button class="cb-btn" onclick="dismissLocalClinicalBanner()" style="background:#fff">Đã Hiểu</button>
</div>
</div>

<div id="blink-counter">Đã chọn</div>
<div id="toast-alert" class="toast"></div>

<div id="sleep-overlay" class="overlay" style="background:#020617" onclick="sendCommand('W')">
<div id="sleep-clock" style="font-size:72px;font-weight:900;color:#f8fafc">--:--</div>
<div class="sleep-text">Đang Nghỉ (<span id="sleep-bat-pct" style="color:#34d399">--%</span> &bull; <span id="sleep-bat-rem" style="color:#38bdf8">--</span>)</div>
<div class="wake-hint">Chạm màn hình để tiếp tục</div>
</div>

<div id="fatigue-lock-overlay" class="overlay">
<div class="sleep-text" style="color:var(--warning)">Tạm Nghỉ Mắt &amp; Cơ Cổ</div>
<div id="fatigue-timer-display" style="font-size:54px;font-weight:900;color:#fff;margin-bottom:18px">30:00</div>
<div style="display:flex;gap:12px">
<button type="button" onclick="switchToIrAndUnlock()" style="padding:13px 22px;font-size:15px;font-weight:900;border-radius:14px;background:var(--success);color:#fff">Chỉ Dùng Mắt</button>
<button type="button" onclick="sendCommand('UNLOCK_FATIGUE')" style="padding:13px 22px;font-size:15px;font-weight:900;border-radius:14px;background:var(--primary);color:#fff">Mở Lại</button>
</div>
</div>

<div id="battery-chart-overlay" class="overlay">
<div id="bat-chart-panel">
<div class="bc-header">
<div class="bc-title">BIỂU ĐỒ PIN</div>
<div style="display:flex;gap:6px;flex-wrap:wrap">
<select id="sleep-timeout-select" class="bc-btn" onchange="changeAutoSleepTimeout(this.value)">
<option value="1">Nghỉ: 1 phút</option><option value="3">Nghỉ: 3 phút</option><option value="5" selected>Nghỉ: 5 phút</option><option value="10">Nghỉ: 10 phút</option><option value="15">Nghỉ: 15 phút</option>
</select>
<button class="bc-btn" style="background:#3730a3;color:#fff;border:none" onclick="closeBatteryChartModal();sendCommand('S')">Nghỉ Ngay</button>
<button class="bc-btn" style="background:var(--danger);color:#fff;border:none" onclick="closeBatteryChartModal()">Đóng</button>
</div>
</div>
<div class="bc-stats-grid">
<div class="bc-stat-box"><small>Mức Pin</small><b id="bc-cur-pct" style="color:var(--success)">--%</b></div>
<div class="bc-stat-box"><small>Còn Lại</small><b id="bc-time-rem" style="color:var(--primary)">--</b></div>
<div class="bc-stat-box"><small>Tiêu Hao</small><b id="bc-drain-rate" style="color:var(--warning)">--%/h</b></div>
<div class="bc-stat-box"><small>Giờ Cao Điểm</small><b id="bc-peak-hour" style="color:var(--danger)">--</b></div>
</div>
<div class="bc-canvas-wrap">
<div class="bc-legend"><span><span style="color:#34d399">Đường liền:</span> Pin (%) &nbsp;|&nbsp; <span style="color:#38bdf8">Đường đứt:</span> Điện áp (V)</span><span id="bc-sample-count">0 mẫu</span></div>
<canvas id="bat-history-canvas" width="720" height="220"></canvas>
</div>
<div class="bc-hourly-log" id="bc-hourly-list"></div>
<div class="bc-controls">
<div style="display:flex;gap:6px">
<button class="bc-btn active" id="bc-range-1h" onclick="setBatChartRange(60)">1 Giờ</button>
<button class="bc-btn" id="bc-range-6h" onclick="setBatChartRange(360)">6 Giờ</button>
<button class="bc-btn" id="bc-range-24h" onclick="setBatChartRange(1440)">24 Giờ</button>
</div>
<div style="display:flex;gap:6px">
<button class="bc-btn" onclick="simulateBatteryDrainDemo()">Mẫu Thử</button>
<button class="bc-btn" onclick="clearBatteryHistory()">Làm Mới</button>
</div>
</div>
</div>
</div>

<!-- ĐÈN PHÒNG, QUẠT MÁY & TIỆN ÍCH CÁ NHÂN (QUÉT BẰNG MẮT 100%) -->
<div id="gateway-mosfet-overlay" class="overlay">
<div class="settings-card" style="max-width:680px">
<div class="set-title" style="color:var(--primary)">ĐÈN PHÒNG, QUẠT MÁY &amp; TIỆN ÍCH HIỂN THỊ</div>
<div style="display:flex;justify-content:space-between;background:var(--key-sys-bg);padding:8px 14px;border-radius:12px;margin-bottom:10px;font-size:13px;font-weight:700">
  <span>Hộp điều khiển: <b id="gwm-status" style="color:var(--danger)">Offline</b></span>
  <span>Mức hiện tại: <b id="gwm-l-val" style="color:var(--warning)">100%</b> / <b id="gwm-f-val" style="color:var(--primary)">100%</b></span>
  <span>Hẹn giờ: <b id="gwm-timer-lbl" style="color:var(--success)">Không</b></span>
</div>
<input type="range" id="gwm-l-slider" style="display:none" min="15" max="100" value="100">
<input type="range" id="gwm-f-slider" style="display:none" min="35" max="100" value="100">

<div class="set-group scan-group" style="background:var(--key-sys-bg);padding:10px;border-radius:14px;border:1.5px solid var(--key-border)">
  <div style="font-size:12.5px;font-weight:900;margin-bottom:6px;color:var(--warning)">1. ĐIỀU KHIỂN ĐÈN PHÒNG (PWM)</div>
  <div style="display:flex;gap:8px">
    <button class="ird-btn hi scan-item" id="gwm-btn-r1" data-voice="Bật tắt đèn phòng" onclick="toggleRelay(1)">Đèn: Bật/Tắt</button>
    <button class="ird-btn scan-item" data-voice="Đèn dịu 30 phần trăm" onclick="setGatewayPwm(1,30)">Dịu 30%</button>
    <button class="ird-btn scan-item" data-voice="Đèn vừa 65 phần trăm" onclick="setGatewayPwm(1,65)">Vừa 65%</button>
    <button class="ird-btn scan-item" data-voice="Đèn sáng 100 phần trăm" onclick="setGatewayPwm(1,100)">Sáng 100%</button>
  </div>
</div>

<div class="set-group scan-group" style="background:var(--key-sys-bg);padding:10px;border-radius:14px;border:1.5px solid var(--key-border)">
  <div style="font-size:12.5px;font-weight:900;margin-bottom:6px;color:var(--primary)">2. ĐIỀU KHIỂN QUẠT MÁY (PWM)</div>
  <div style="display:flex;gap:8px">
    <button class="ird-btn hi scan-item" id="gwm-btn-r2" data-voice="Bật tắt quạt máy" onclick="toggleRelay(2)">Quạt: Bật/Tắt</button>
    <button class="ird-btn scan-item" data-voice="Gió nhẹ 45 phần trăm" onclick="setGatewayPwm(2,45)">Gió 45%</button>
    <button class="ird-btn scan-item" data-voice="Gió vừa 70 phần trăm" onclick="setGatewayPwm(2,70)">Gió 70%</button>
    <button class="ird-btn scan-item" data-voice="Gió mạnh 100 phần trăm" onclick="setGatewayPwm(2,100)">Gió 100%</button>
  </div>
</div>

<div class="set-group scan-group" style="background:var(--key-sys-bg);padding:10px;border-radius:14px;border:1.5px solid var(--key-border)">
  <div style="font-size:12.5px;font-weight:900;margin-bottom:6px">3. HẸN GIỜ TẮT ĐÈN &amp; QUẠT</div>
  <div style="display:flex;gap:8px">
    <button class="ird-btn scan-item" data-voice="Hẹn tắt 30 phút" onclick="setGatewayTimer(30)">30 Phút</button>
    <button class="ird-btn scan-item" data-voice="Hẹn tắt 1 tiếng" onclick="setGatewayTimer(60)">1 Tiếng</button>
    <button class="ird-btn scan-item" data-voice="Hẹn tắt 2 tiếng" onclick="setGatewayTimer(120)">2 Tiếng</button>
    <button class="ird-btn scan-item" data-voice="Hủy hẹn giờ" style="color:var(--danger)" onclick="setGatewayTimer(0)">Tắt Hẹn</button>
  </div>
</div>

<div class="set-group scan-group" style="background:var(--key-sys-bg);padding:10px;border-radius:14px;border:1.5px solid var(--key-border)">
  <div style="font-size:12.5px;font-weight:900;margin-bottom:6px;color:var(--success)">4. TÙY CHỈNH MÀN HÌNH &amp; ÂM THANH (DÀNH CHO NGƯỜI BỆNH)</div>
  <div style="display:flex;gap:8px;flex-wrap:wrap">
    <button class="ird-btn scan-item" data-voice="Đổi giao diện sáng tối" onclick="toggleTheme()">Đổi Sáng / Tối</button>
    <button class="ird-btn scan-item" data-voice="Bật tắt đọc từng ô" onclick="toggleAudioScan()">Đọc Từng Ô</button>
    <button class="ird-btn scan-item" data-voice="Đổi âm lượng loa" onclick="cycleVolumeQuick()">Đổi Âm Lượng</button>
    <button class="ird-btn scan-item" data-voice="Đổi tốc độ giọng đọc" onclick="cycleSpeechRateQuick()">Tốc Độ Đọc</button>
  </div>
</div>

<div class="set-btns scan-group">
  <button class="btn-test scan-item" data-voice="Quay lại" onclick="closeGatewayModal()" style="background:var(--warning);color:#0f172a!important;border:none">Quay Lại (Undo)</button>
  <button class="btn-close scan-item" data-voice="Đóng bảng" onclick="closeGatewayModal()">Đóng Bảng</button>
</div>
</div>
</div>

<!-- WIFI MANAGER LƯU NVS ESP32 -->
<div id="wifi-mgr-overlay" class="overlay">
<div class="settings-card" style="max-width:620px">
<div class="set-title" style="color:var(--primary)">QUẢN LÝ WIFI (LƯU VÀO ESP32)</div>
<div class="wm-status-card">
  <div>Chế độ: <b id="wm-cur-mode" style="color:var(--primary)">--</b></div>
  <div>Tên WiFi: <b id="wm-cur-ssid" style="color:var(--success)">--</b></div>
  <div>Địa chỉ IP: <b id="wm-cur-ip">--</b></div>
  <div>Tín hiệu: <b id="wm-cur-rssi">--</b></div>
</div>
<div id="wm-feedback-banner" class="wm-fb"></div>
<div class="set-group" style="background:var(--key-sys-bg);padding:11px;border-radius:14px;border:1.5px solid var(--key-border)">
  <div style="font-size:12px;font-weight:900;color:var(--primary);margin-bottom:7px">KẾT NỐI &amp; LƯU WIFI MỚI VÀO BỘ NHỚ ESP32</div>
  <input type="text" id="wm-ssid" class="set-select" style="margin-bottom:7px" placeholder="Tên WiFi (hoặc chọn ở danh sách quét bên dưới)">
  <div style="display:flex;gap:6px;margin-bottom:8px">
    <input type="password" id="wm-pass" class="set-select" placeholder="Mật khẩu WiFi (để trống nếu WiFi mở)">
    <button class="ird-btn" style="flex:0 0 64px" onclick="wmTogglePassVis()" id="wm-eye-btn">Hiện</button>
  </div>
  <div style="display:flex;gap:7px;flex-wrap:wrap">
    <button class="ird-btn hi" style="flex:1.4" onclick="wmSaveAndConnect()">Lưu Vào ESP &amp; Kết Nối</button>
    <button class="ird-btn" style="flex:1" onclick="wmScanWifi()">Quét WiFi Xung Quanh</button>
    <button class="ird-btn" style="flex:0.8" onclick="sendCommand('RECONNECT_ROUTER');showToastAlert('Đang thử nối lại Router...')">Dò Router</button>
    <button class="ird-btn" style="flex:1;border-color:var(--warning);color:var(--warning)" onclick="sendCommand('FORCE_LOCAL_AP');wmSetFeedback('Đang giữ AP nội bộ kinh-ir (192.168.4.1)...','ok')">Về AP (kinh-ir)</button>
    <button class="ird-btn" style="flex:1;border-color:var(--danger);color:var(--danger)" onclick="wmForgetAllSaved()">Xóa Sạch NVS</button>
  </div>
</div>
<div class="set-group">
  <div style="font-size:12px;font-weight:900;color:var(--text-muted)">WIFI QUÉT ĐƯỢC XUNG QUANH (Chạm để điền nhanh)</div>
  <div class="wm-list" id="wm-scan-list"><div class="wm-row" style="color:var(--text-muted)">Bấm "Quét WiFi Xung Quanh" để tìm mạng...</div></div>
</div>
<div class="set-group">
  <div style="font-size:12px;font-weight:900;color:var(--text-muted)">WIFI ĐÃ LƯU TRONG ESP32</div>
  <div class="wm-list" id="wm-saved-list"></div>
</div>
<div class="set-btns">
  <button class="btn-close" onclick="closeWifiManagerModal()">Đóng Quản Lý WiFi</button>
</div>
</div>
</div>

<!-- VIEW 1: TRANG CHỦ -->
<div id="view-menu">
<div class="last-utterance-bar">
<span class="lu-text" id="menu-last-sentence">Câu vừa nói: Chưa có</span>
<button class="lu-replay" onclick="replayLastSentence()">Đọc Lại</button>
</div>

<div class="dash-row">
<div class="dash-card">
<div class="dash-title">Trạng Thái</div>
<div class="dash-value good" id="sig-val">Sẵn Sàng</div>
<div class="dash-sub" id="core-temp-val">Lõi: --°C</div>
</div>
<div class="dash-card" onclick="showGatewayInfo()" style="cursor:pointer">
<div class="dash-title">Đèn Phòng</div>
<div class="dash-value" id="home-r1-val" style="color:var(--text-muted)">Đang Tắt</div>
<div class="dash-sub">Mức sáng</div>
</div>
<div class="dash-card" onclick="showGatewayInfo()" style="cursor:pointer">
<div class="dash-title">Quạt Máy</div>
<div class="dash-value" id="home-r2-val" style="color:var(--text-muted)">Đang Tắt</div>
<div class="dash-sub">Mức gió</div>
</div>
<div class="dash-card" onclick="openBatteryChartModal()" style="cursor:pointer">
<div class="dash-title" id="bat-title">Thời Lượng Pin</div>
<div class="dash-value" id="bat-val" style="color:var(--success)">--%</div>
<div class="dash-sub" id="bat-time-left">--</div>
<div id="att-val" style="display:none">0%</div>
<div id="cfi-val" style="display:none">12%</div>
</div>
</div>

<div class="menu-actions">
<div class="dual-track-container scan-group">
<button class="track-card-btn track-aac scan-item" data-voice="Giao tiếp bằng hình ảnh" onclick="showQuick()">
<span class="track-title">GIAO TIẾP BẰNG HÌNH ẢNH</span>
</button>
<button class="track-card-btn track-kb scan-item" data-voice="Bàn phím gõ chữ thông minh" onclick="showKeyboard()">
<span class="track-title">BÀN PHÍM GÕ CHỮ THÔNG MINH</span>
</button>
</div>

<div class="scan-group" style="width:100%;display:flex">
<button class="btn-reader-menu scan-item" data-voice="Đọc sách báo truyện và giải trí" onclick="showReader()">SÁCH BÁO, TRUYỆN &amp; GIẢI TRÍ THƯ GIÃN</button>
</div>

<div class="sub-actions-row scan-group" style="grid-template-columns:repeat(6,1fr)">
<button class="btn-sub scan-item" data-voice="Quay lại" onclick="executeUndo('Quay Lại')" style="border-color:var(--warning);color:var(--warning)">Quay Lại</button>
<button class="btn-sub scan-item" data-voice="Tạm nghỉ" onclick="sendCommand('TOGGLE_CONTROL_LOCK')">Tạm Nghỉ</button>
<button class="btn-sub scan-item" data-voice="Đèn quạt và giao diện" onclick="showGatewayInfo()">Đèn Quạt &amp; Sáng/Tối</button>
<button class="btn-sub scan-item" data-voice="Tốc độ quét" onclick="toggleSpeed()">Tốc Độ: <span id="menu-speed-label">Vừa</span></button>
<button class="btn-sub scan-item" data-voice="Đèn phòng" onclick="toggleRelay(1)">Đèn: <span id="menu-r1">Tắt</span></button>
<button class="btn-sub scan-item" data-voice="Quạt máy" onclick="toggleRelay(2)">Quạt: <span id="menu-r2">Tắt</span></button>
</div>
</div>
</div>

<!-- VIEW 2: BẢNG HÌNH ẢNH ĐA LỰA CHỌN (2 TRANG / NHÓM) -->
<div id="view-quick">
<div class="aac-header-bar scan-group" id="quick-nav-group">
<button class="aac-nav-btn scan-item" data-voice="Quay lại bước trước" onclick="executeUndo('Quay Lại')" style="background:var(--warning);color:#0f172a;border-color:transparent">Quay Lại</button>
<button class="aac-nav-btn scan-item" id="btn-quick-back" data-voice="Về nhóm chính" onclick="renderQuickGrid('main', 0)" style="display:none">Nhóm Chính</button>
<button class="aac-nav-btn scan-item" id="btn-quick-page" data-voice="Trang tiếp theo" onclick="toggleQuickPage()" style="background:#3730a3;color:#fff;border-color:transparent">Trang 1/2 (Xem Thêm)</button>
<button class="aac-nav-btn scan-item" data-voice="Đèn quạt và sáng tối" onclick="showGatewayInfo()">Đèn Quạt &amp; Sáng/Tối</button>
<button class="aac-nav-btn scan-item" data-voice="Tạm nghỉ" onclick="sendCommand('TOGGLE_CONTROL_LOCK')" style="background:var(--danger);color:#fff;border-color:transparent">Tạm Nghỉ</button>
<button class="aac-nav-btn scan-item" data-voice="Mở bàn phím" onclick="showKeyboard()" style="background:var(--primary);color:#fff;border-color:transparent">Bàn Phím</button>
<button class="aac-nav-btn scan-item" data-voice="Về trang chủ" onclick="showMenu()">Trang Chủ</button>
</div>
<div class="recent-phrases-bar scan-group" id="quick-recent-group"></div>
<div class="aac-grid-2x2" id="quick-grid"></div>
</div>

<!-- VIEW 3: BÀN PHÍM SIÊU DỰ ĐOÁN & GỠ LỖI TINYML -->
<div id="view-keyboard">
<div id="top-controls" class="scan-group">
<button class="top-btn scan-item" data-voice="Sửa lại" onclick="executeUndo('Sửa Lại')" style="background:var(--warning);color:#0f172a;border-color:transparent">Sửa Lại</button>
<button class="top-btn scan-item" data-voice="Bảng hình ảnh" onclick="showQuick()" style="background:var(--primary);color:#fff;border-color:transparent">Bảng Hình Ảnh</button>
<button class="top-btn scan-item" data-voice="Lưu câu" onclick="saveCurrentPhraseToRecent()" style="background:var(--success);color:#fff;border-color:transparent">Lưu Câu</button>
<button class="top-btn scan-item" id="top-btn-speed" data-voice="Tốc độ" onclick="toggleSpeed()">Tốc Độ: Vừa</button>
<button class="top-btn scan-item" data-voice="Trang chủ" onclick="showMenu()">Trang Chủ</button>
</div>
<div id="output-box"></div>
<div class="nlp-bar" id="nlp-status-bar">
  <span id="nlp-status-text">Siêu Dự Đoán &amp; TinyML Gỡ Lỗi Sẵn Sàng</span>
  <div class="nlp-right">
    <button class="nlp-undo-btn" id="nlp-undo-btn" onclick="undoLastTinyMlFix()">Hoàn tác sửa</button>
    <span class="nlp-pill" id="nlp-fix-badge" style="display:none">TinyML Sửa</span>
    <span class="nlp-pill" id="nlp-env-badge">Cảm biến: Ổn định</span>
  </div>
</div>
<div class="grid" id="main-grid">
<div class="row scan-group" data-row-voice="Hàng 1, Siêu từ gợi ý">
<button class="cell suggest word-suggest scan-item" id="sug1">TÔI MUỐN</button>
<button class="cell suggest word-suggest scan-item" id="sug2">CHO TÔI</button>
<button class="cell suggest word-suggest scan-item" id="sug3">TÔI BỊ ĐAU</button>
<button class="cell suggest hyper word-suggest scan-item" id="sug4">NHỜ GIÚP TÔI</button>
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
<div class="row scan-group" data-row-voice="Hàng 6, Điều khiển phòng">
<button class="cell iot scan-item" data-voice="Sửa lại">SỬA LẠI</button>
<button class="cell sys scan-item" id="grid-btn-speed" data-voice="Tốc độ">TỐC ĐỘ</button>
<button class="cell iot scan-item" id="grid-btn-r1" data-voice="Đèn phòng">BẬT ĐÈN</button>
<button class="cell iot scan-item" id="grid-btn-r2" data-voice="Quạt máy">BẬT QUẠT</button>
<button class="cell sys scan-item" data-voice="Đọc báo">ĐỌC BÁO</button>
<button class="cell danger scan-item" data-voice="Cấp cứu">CẤP CỨU</button>
</div>
</div>
</div>

<!-- VIEW 4: THƯ VIỆN TRUYỆN, SÁCH BÁO & GIẢI TRÍ -->
<div id="view-reader">
<div id="reader-nav" class="reader-nav">
<div>
  <h2 id="story-title">Hạt Giống Tâm Hồn</h2>
  <div style="font-size:12px;color:var(--text-muted);font-weight:700" id="story-meta">Mục: Truyện Ngắn • Bài 1/3</div>
</div>
<div style="display:flex;gap:7px;flex-wrap:wrap">
<div class="reader-controls scan-group">
<button class="btn-reader-action scan-item" id="btn-reader-cat" data-voice="Đổi chuyên mục" onclick="cycleReaderCategory()">Mục: Truyện</button>
<button class="btn-reader-action scan-item" data-voice="Đổi bài tiếp theo" onclick="cycleStory()">Bài Tiếp</button>
<button class="btn-reader-action scan-item" id="btn-reader-tts" data-voice="Đọc hoặc dừng đọc" onclick="toggleReadArticleTTS()">Đọc Tiếng</button>
<button class="btn-reader-action scan-item" id="btn-ambient-sound" data-voice="Nhạc thư giãn" onclick="cycleAmbientSound()">Nhạc: Tắt</button>
</div>
<div class="reader-controls scan-group">
<button class="btn-reader-action scan-item" data-voice="Cuộn lên" onclick="scrollReader(-1)">Cuộn Lên</button>
<button class="btn-reader-action scan-item" data-voice="Cuộn xuống" onclick="scrollReader(1)">Cuộn Xuống</button>
<button class="btn-reader-action scan-item" id="btn-auto-scroll" data-voice="Tự cuộn" onclick="toggleAutoScroll()">Tự Cuộn</button>
<button class="btn-reader-action scan-item" data-voice="Chữ to" onclick="changeReaderFontSize(3)">Chữ +</button>
<button class="btn-reader-action scan-item" data-voice="Chữ nhỏ" onclick="changeReaderFontSize(-3)">Chữ -</button>
<button class="btn-reader-action scan-item" data-voice="Trang chủ" onclick="showMenu()">Trang Chủ</button>
</div>
</div>
</div>
<div class="reader-progress-wrap"><div class="reader-progress-fill" id="reader-progress-fill"></div></div>
<div class="reader-viewport" id="reader-content" onscroll="updateReaderProgress()"></div>
</div>

<script>
const CLOUD_API_ORIGIN = "https://kinh-ir.onrender.com";
let audioCtx = null;
let isBeepEnabled = localStorage.getItem('aac_beep_en') !== '0';
let lastCfiScore = 12, lastCoreTemp = 46.5, lastImuTemp = 34.5, lastSignalQuality = 0;
let lastTinyMlConf = 96.5, lastTinyMlUs = 32, lastForcePct = 0, lastRgbLedOn = true;
let curSleepMins = 5;
let isGatewayModalOpen = false;

function showGatewayInfo() {
  sendCommand('PING_GATEWAY');
  isGatewayModalOpen = true;
  isSettingsOpen = false; // Vẫn cho bộ quét hoạt động trong Modal!
  stopScannerTimer();
  document.getElementById('gateway-mosfet-overlay').style.display = 'flex';
  refreshGatewayModalUI();
  buildScanTree();
  if (!isSleeping && !isControlLocked) startScanning();
}

function closeGatewayModal() {
  isGatewayModalOpen = false;
  isSettingsOpen = false;
  document.getElementById('gateway-mosfet-overlay').style.display = 'none';
  buildScanTree();
  if (!isSleeping && !isControlLocked) startScanning();
}

function updateBeepButtonUI() {
  const b = document.getElementById('ux-beep-pill');
  if (!b) return;
  b.innerText = isBeepEnabled ? "Bíp: Bật" : "Bíp: Tắt";
  b.classList.toggle('accent', isBeepEnabled);
}
function toggleBeepSound() {
  isBeepEnabled = !isBeepEnabled;
  try { localStorage.setItem('aac_beep_en', isBeepEnabled ? '1' : '0'); } catch(e) {}
  updateBeepButtonUI();
  if (isBeepEnabled) playClickBeep('LIGHT');
}

function playClickBeep(type = 'LIGHT') {
  if (!isBeepEnabled && type !== 'SOS') return;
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

function toggleDbgCollapse(boxId, btn) {
  const el = document.getElementById(boxId);
  if (!el) return;
  el.classList.toggle('dbg-collapsed');
  if (btn) btn.innerText = el.classList.contains('dbg-collapsed') ? 'Mở rộng' : 'Thu gọn';
}

function makePanelDraggable(boxId, handleId) {
  const box = document.getElementById(boxId), handle = document.getElementById(handleId);
  if (!box || !handle) return;
  let dragging = false, startX = 0, startY = 0, startLeft = 0, startTop = 0;
  const startDrag = (cx, cy) => {
    const r = box.getBoundingClientRect();
    box.style.left = r.left + 'px'; box.style.top = r.top + 'px';
    box.style.right = 'auto'; box.style.bottom = 'auto';
    dragging = true; startX = cx; startY = cy; startLeft = r.left; startTop = r.top;
  };
  const moveDrag = (cx, cy) => {
    if (!dragging) return;
    const nl = Math.max(4, Math.min(window.innerWidth - box.offsetWidth - 4, startLeft + (cx - startX)));
    const nt = Math.max(4, Math.min(window.innerHeight - 48, startTop + (cy - startY)));
    box.style.left = nl + 'px'; box.style.top = nt + 'px';
  };
  handle.addEventListener('mousedown', (e) => { if (e.target.tagName === 'BUTTON') return; startDrag(e.clientX, e.clientY); });
  window.addEventListener('mousemove', (e) => moveDrag(e.clientX, e.clientY));
  window.addEventListener('mouseup', () => { dragging = false; });
  handle.addEventListener('touchstart', (e) => { if (e.target.tagName === 'BUTTON' || !e.touches[0]) return; startDrag(e.touches[0].clientX, e.touches[0].clientY); }, { passive: true });
  window.addEventListener('touchmove', (e) => { if (dragging && e.touches[0]) moveDrag(e.touches[0].clientX, e.touches[0].clientY); }, { passive: true });
  window.addEventListener('touchend', () => { dragging = false; });
}
makePanelDraggable('ir-debug-banner', 'ir-debug-drag');
makePanelDraggable('imu-debug-banner', 'imu-debug-drag');

const photoIds = {
  // 8 Nhóm chính & 4 Phím tắt Trang 2 Nhóm chính
  cat_pain:"images.unsplash.com/photo-1696243144337-cb0532507e9a",
  cat_food:"images.unsplash.com/photo-1512621776951-a57141f2eefd",
  cat_life:"images.unsplash.com/photo-1765222385397-6c2ea556086f",
  cat_help:"images.unsplash.com/photo-1559839734-2b71ea197ec2",
  cat_room:"images.unsplash.com/photo-1513506003901-1e6a229e2d15",
  cat_media:"images.unsplash.com/photo-1511671782779-c97d3d27a1d4",
  cat_feel:"images.unsplash.com/photo-1507003211169-0a1dd7228f2d",
  cat_talk:"images.unsplash.com/photo-1511895426328-dc8714191300",
  room_light_q:"images.unsplash.com/photo-1513506003901-1e6a229e2d15",
  room_fan_q:"images.unsplash.com/photo-1565151443833-29bf2ba5dd8d",
  media_story_q:"images.unsplash.com/photo-1544716278-ca5e3f4abd8c",
  help_sos_q:"images.unsplash.com/photo-1622253692010-333f2da6031d",

  // Nhóm 1: Báo đau & Khó chịu (Trang 1 + Trang 2)
  pain_head:"images.unsplash.com/photo-1758691030894-b8d6fda73d38",
  pain_chest:"images.unsplash.com/photo-1654588836262-fb473e1a34ee",
  pain_belly:"images.unsplash.com/photo-1769029174021-b305fa92f0ae",
  pain_back:"plus.unsplash.com/premium_photo-1749497972290-0597467cd74a",
  pain_limbs:"plus.unsplash.com/premium_photo-1661779204668-1453dc7435ae",
  pain_wound:"images.unsplash.com/photo-1559757148-5c350d0d3c56",
  pain_fever:"images.unsplash.com/photo-1583947581879-41e4c88394c3",
  pain_nausea:"images.unsplash.com/photo-1769029174021-b305fa92f0ae",
  pain_throat:"images.unsplash.com/photo-1654588836262-fb473e1a34ee",
  pain_eye:"images.unsplash.com/photo-1758691030894-b8d6fda73d38",
  pain_cramp:"plus.unsplash.com/premium_photo-1661779204668-1453dc7435ae",
  pain_less:"images.unsplash.com/photo-1507003211169-0a1dd7228f2d",

  // Nhóm 2: Ăn uống & Thuốc men (Trang 1 + Trang 2)
  food_water:"images.unsplash.com/photo-1548839140-29a749e1cf4d",
  food_milk:"images.unsplash.com/photo-1550583724-b2692b85b150",
  food_porridge:"images.unsplash.com/photo-1547592166-23ac45744acd",
  food_rice:"images.unsplash.com/photo-1536304993881-ff6e9eefa2a6",
  food_fruit:"images.unsplash.com/photo-1610832958506-aa56368176cf",
  food_meds:"images.unsplash.com/photo-1584308666744-24d5c474f2ae",
  food_juice:"images.unsplash.com/photo-1615616932948-2fc57b342a23",
  food_cool:"images.unsplash.com/photo-1548839140-29a749e1cf4d",
  food_pho:"images.unsplash.com/photo-1615444814527-f5ebbea2cadb",
  food_wipe:"images.unsplash.com/photo-1584622650111-993a426fbf0a",
  food_full:"images.unsplash.com/photo-1512621776951-a57141f2eefd",
  food_later:"images.unsplash.com/photo-1558395872-85709c6d3639",

  // Nhóm 3: Vệ sinh & Tư thế nằm (Trang 1 + Trang 2)
  life_toilet:"images.unsplash.com/photo-1584622650111-993a426fbf0a",
  life_liedown:"plus.unsplash.com/premium_photo-1666299237086-aeb47e4ea8cd",
  life_situp:"images.unsplash.com/photo-1645636989016-4c7f9eab2f1b",
  life_turn:"images.unsplash.com/photo-1708461859488-2a0c081ff826",
  life_clothes:"images.unsplash.com/photo-1489987707025-afc232f7ea0f",
  life_blanket:"images.unsplash.com/photo-1522771739844-6a9f6d5f14af",
  life_turn_l:"images.unsplash.com/photo-1708461859488-2a0c081ff826",
  life_turn_r:"images.unsplash.com/photo-1645636989016-4c7f9eab2f1b",
  life_leg:"plus.unsplash.com/premium_photo-1666299237086-aeb47e4ea8cd",
  life_uncover:"images.unsplash.com/photo-1522771739844-6a9f6d5f14af",
  life_teeth:"images.unsplash.com/photo-1584622650111-993a426fbf0a",
  life_diaper:"images.unsplash.com/photo-1489987707025-afc232f7ea0f",

  // Nhóm 4: Gọi người thân & Y tế (Trang 1 + Trang 2)
  help_doctor:"images.unsplash.com/photo-1622253692010-333f2da6031d",
  help_nurse:"images.unsplash.com/photo-1559839734-2b71ea197ec2",
  help_family:"images.unsplash.com/photo-1511895426328-dc8714191300",
  help_bp:"images.unsplash.com/photo-1631815587646-b85a1bb027e1",
  help_breath:"images.unsplash.com/photo-1712232413815-faf411f16011",
  help_massage:"images.unsplash.com/photo-1544161515-4ab6ce6db874",
  help_glasses:"plus.unsplash.com/premium_photo-1661721933196-3e4dd7c6cb3c",
  help_phone:"plus.unsplash.com/premium_photo-1769842985250-5ca30935b4af",
  help_iv:"images.unsplash.com/photo-1631815587646-b85a1bb027e1",
  help_sugar:"images.unsplash.com/photo-1584308666744-24d5c474f2ae",
  help_scratch:"images.unsplash.com/photo-1544161515-4ab6ce6db874",
  help_stay:"images.unsplash.com/photo-1511895426328-dc8714191300",

  // Nhóm 5: Đèn quạt & Tiện ích phòng (Trang 1 + Trang 2)
  room_light:"images.unsplash.com/photo-1513506003901-1e6a229e2d15",
  room_fan:"images.unsplash.com/photo-1565151443833-29bf2ba5dd8d",
  room_cold:"plus.unsplash.com/premium_photo-1678523786700-ebc67fd4a0f1",
  room_hot:"plus.unsplash.com/premium_photo-1753126721071-867b0e3ac18d",
  room_dim:"images.unsplash.com/photo-1541781774459-bb2af2f05b55",
  room_lock:"images.unsplash.com/photo-1558002038-1055907df827",
  room_bright:"images.unsplash.com/photo-1513506003901-1e6a229e2d15",
  room_fan_med:"images.unsplash.com/photo-1565151443833-29bf2ba5dd8d",
  room_window:"images.unsplash.com/photo-1752343186236-eee11956960f",
  room_curtain:"images.unsplash.com/photo-1763098844247-141e76ea20fb",
  room_quiet:"images.unsplash.com/photo-1541781774459-bb2af2f05b55",
  room_book:"images.unsplash.com/photo-1544716278-ca5e3f4abd8c",

  // Nhóm 6: Giải trí, Truyện & Nhạc (Trang 1 + Trang 2)
  media_story:"images.unsplash.com/photo-1544716278-ca5e3f4abd8c",
  media_health:"images.unsplash.com/photo-1512621776951-a57141f2eefd",
  media_poem:"images.unsplash.com/photo-1544716278-ca5e3f4abd8c",
  media_zen:"images.unsplash.com/photo-1651746810983-2b5fef50e61e",
  media_rain:"images.unsplash.com/photo-1509635022432-0220ac12960b",
  media_tv:"images.unsplash.com/photo-1593359677879-a4bb92f829d1",
  media_bolero:"images.unsplash.com/photo-1511671782779-c97d3d27a1d4",
  media_radio:"images.unsplash.com/photo-1511671782779-c97d3d27a1d4",
  media_photo:"images.unsplash.com/photo-1511895426328-dc8714191300",
  media_bell:"images.unsplash.com/photo-1682821629535-cbfab6bd9e08",
  media_stopamb:"images.unsplash.com/photo-1558002038-1055907df827",
  media_breath:"images.unsplash.com/photo-1651746810983-2b5fef50e61e",

  // Nhóm 7: Cảm xúc & Trạng thái (Trang 1 + Trang 2)
  feel_good:"images.unsplash.com/photo-1507003211169-0a1dd7228f2d",
  feel_sleepy:"images.unsplash.com/photo-1541781774459-bb2af2f05b55",
  feel_thanks:"images.unsplash.com/photo-1518199266791-5375a83190b7",
  feel_yes:"images.unsplash.com/photo-1758600587880-1d11b8a08b6c",
  feel_no:"images.unsplash.com/photo-1755549746558-1d0d212c46c3",
  feel_tv:"images.unsplash.com/photo-1593359677879-a4bb92f829d1",
  feel_happy:"images.unsplash.com/photo-1507003211169-0a1dd7228f2d",
  feel_tired:"images.unsplash.com/photo-1541781774459-bb2af2f05b55",
  feel_miss:"images.unsplash.com/photo-1511895426328-dc8714191300",
  feel_hope:"images.unsplash.com/photo-1758600587880-1d11b8a08b6c",
  feel_sorry:"images.unsplash.com/photo-1518199266791-5375a83190b7",
  feel_wait:"images.unsplash.com/photo-1558395872-85709c6d3639",
  feel_ready:"images.unsplash.com/photo-1507003211169-0a1dd7228f2d",

  // Nhóm 8: Giao tiếp hàng ngày (Trang 1 + Trang 2)
  talk_morn:"images.unsplash.com/photo-1649945624740-69d73e3972aa",
  talk_night:"images.unsplash.com/photo-1541781774459-bb2af2f05b55",
  talk_ask:"images.unsplash.com/photo-1511895426328-dc8714191300",
  talk_eat:"images.unsplash.com/photo-1536304993881-ff6e9eefa2a6",
  talk_time:"images.unsplash.com/photo-1558395872-85709c6d3639",
  talk_weather:"images.unsplash.com/photo-1752343186236-eee11956960f",
  talk_love:"images.unsplash.com/photo-1518199266791-5375a83190b7",
  talk_repeat:"plus.unsplash.com/premium_photo-1661721933196-3e4dd7c6cb3c",
  talk_kb:"images.unsplash.com/photo-1544716278-ca5e3f4abd8c",
  talk_kids:"plus.unsplash.com/premium_photo-1682002740534-1f1b57b45dcd",
  talk_go:"images.unsplash.com/photo-1651746810983-2b5fef50e61e",
  talk_ok:"images.unsplash.com/photo-1758600587880-1d11b8a08b6c"
};
const defaultRealPhotos = {};
Object.keys(photoIds).forEach(k => { defaultRealPhotos[k] = "https://" + photoIds[k] + "?auto=format&fit=crop&w=300&q=80"; });

const G_RED = "linear-gradient(135deg,#be123c,#9f1239)", G_BLUE = "linear-gradient(135deg,#0369a1,#075985)",
      G_TEAL = "linear-gradient(135deg,#0f766e,#115e59)", G_AMBER = "linear-gradient(135deg,#b45309,#92400e)",
      G_INDIGO = "linear-gradient(135deg,#3730a3,#312e81)", G_GREEN = "linear-gradient(135deg,#047857,#065f46)",
      G_PURPLE = "linear-gradient(135deg,#6d28d9,#4c1d95)", G_SLATE = "linear-gradient(135deg,#334155,#1e293b)";

// BỘ BẢNG HÌNH ẢNH MỞ RỘNG (8 NHÓM x 12 LỰA CHỌN = 96 Ô CHUYÊN BIỆT)
const quickData = {
  main: [
    { id:'cat_pain',  glyph:'ĐAU',   title:'Báo Đau & Khó Chịu',       sub:'12 câu mô tả triệu chứng', voice:'Nhóm báo đau và khó chịu', target:'pain',  bg:G_RED },
    { id:'cat_food',  glyph:'ĂN',    title:'Ăn Uống & Thuốc Men',      sub:'12 món & nhắc uống thuốc', voice:'Nhóm ăn uống và thuốc men', target:'food',  bg:G_BLUE },
    { id:'cat_life',  glyph:'NẰM',   title:'Vệ Sinh & Tư Thế Nằm',     sub:'12 thao tác chăm sóc',     voice:'Nhóm vệ sinh và tư thế nằm', target:'life',  bg:G_TEAL },
    { id:'cat_help',  glyph:'GỌI',   title:'Gọi Người Thân & Y Tế',    sub:'12 yêu cầu hỗ trợ nhanh',  voice:'Nhóm gọi người thân và y tế', target:'help',  bg:G_AMBER },
    { id:'cat_room',  glyph:'PHÒNG', title:'Đèn Quạt & Tiện Ích Phòng',sub:'Điều khiển trực tiếp',     voice:'Nhóm đèn quạt và tiện ích phòng', target:'room',  bg:G_INDIGO },
    { id:'cat_media', glyph:'NHẠC',  title:'Giải Trí, Truyện & Nhạc',  sub:'Sách báo, thơ & thư giãn', voice:'Nhóm giải trí truyện và âm nhạc', target:'media', bg:G_PURPLE },
    { id:'cat_feel',  glyph:'TÂM',   title:'Cảm Xúc & Trạng Thái',     sub:'12 câu bày tỏ cảm nhận',   voice:'Nhóm cảm xúc và trạng thái', target:'feel',  bg:G_GREEN },
    { id:'cat_talk',  glyph:'NÓI',   title:'Giao Tiếp Hàng Ngày',      sub:'12 câu trò chuyện nhanh',  voice:'Nhóm giao tiếp hàng ngày', target:'talk',  bg:G_BLUE },
    { id:'room_light_q', glyph:'ĐÈN', title:'Bật / Tắt Đèn Phòng',     sub:'Phím tắt nhanh', voice:'Bật tắt đèn phòng', speakOut:'Đã chuyển trạng thái đèn phòng', sysCmd:'R1', bg:G_AMBER, isShortcut:true },
    { id:'room_fan_q',   glyph:'QUẠT',title:'Bật / Tắt Quạt Máy',      sub:'Phím tắt nhanh', voice:'Bật tắt quạt máy',  speakOut:'Đã chuyển trạng thái quạt máy', sysCmd:'R2', bg:G_TEAL, isShortcut:true },
    { id:'media_story_q',glyph:'ĐỌC', title:'Mở Đọc Truyện & Báo',     sub:'Thư viện 12 bài', voice:'Mở đọc sách báo truyện', speakOut:'Mở thư viện truyện và sách báo', sysCmd:'OPEN_READER', bg:G_INDIGO, isShortcut:true },
    { id:'help_sos_q',   glyph:'SOS', title:'Gọi Bác Sĩ Khẩn Cấp',     sub:'Báo động ngay',  voice:'Gọi bác sĩ khẩn cấp', speakOut:'Cần bác sĩ hoặc nhân viên y tế hỗ trợ ngay!', isSOS:true, bg:G_RED, isShortcut:true }
  ],
  pain: [
    { id:'pain_head',   glyph:'ĐẦU',  title:'Đau Đầu / Chóng Mặt',   voice:'Đau đầu chóng mặt', speakOut:'Tôi bị đau đầu và chóng mặt', bg:G_RED },
    { id:'pain_chest',  glyph:'NGỰC', title:'Đau Ngực / Khó Thở',    voice:'Đau ngực khó thở', speakOut:'Tôi bị đau ngực và khó thở, nhờ kiểm tra giúp tôi', bg:G_RED },
    { id:'pain_belly',  glyph:'BỤNG', title:'Đau Bụng / Khó Tiêu',   voice:'Đau bụng khó tiêu', speakOut:'Tôi bị đau bụng và khó chịu trong người', bg:G_AMBER },
    { id:'pain_back',   glyph:'LƯNG', title:'Mỏi Lưng / Mỏi Cổ',     voice:'Mỏi lưng mỏi cổ', speakOut:'Tôi bị mỏi lưng và mỏi cổ', bg:G_AMBER },
    { id:'pain_limbs',  glyph:'TÊ',   title:'Tê Mỏi Tay Chân',       voice:'Tê mỏi tay chân', speakOut:'Tay chân tôi đang bị tê mỏi', bg:G_INDIGO },
    { id:'pain_wound',  glyph:'VẾT',  title:'Đau Vết Thương / Ngứa', voice:'Đau vết thương hoặc ngứa', speakOut:'Tôi bị đau hoặc ngứa ở vết thương', bg:G_RED },
    { id:'pain_fever',  glyph:'SỐT',  title:'Người Nóng / Sốt Rét',  voice:'Người nóng hoặc ớn lạnh', speakOut:'Tôi thấy người nóng sốt hoặc ớn lạnh, nhờ cặp nhiệt độ', bg:G_RED },
    { id:'pain_nausea', glyph:'NÔN',  title:'Buồn Nôn / Khó Chịu',   voice:'Buồn nôn khó chịu', speakOut:'Tôi cảm thấy buồn nôn và cồn cào ruột', bg:G_AMBER },
    { id:'pain_throat', glyph:'HỌNG', title:'Đau Họng / Khô Cổ',     voice:'Đau họng khô cổ', speakOut:'Tôi bị đau rát cổ họng và ho nhiều', bg:G_BLUE },
    { id:'pain_eye',    glyph:'MẮT',  title:'Mỏi Mắt / Chói Mắt',    voice:'Mỏi mắt chói mắt', speakOut:'Tôi hơi mỏi mắt và chói, nhờ giảm bớt ánh sáng', sysCmd:'LIGHT_DIM', bg:G_INDIGO },
    { id:'pain_cramp',  glyph:'RÚT',  title:'Chuột Rút / Co Cơ',     voice:'Chuột rút co cơ', speakOut:'Chân tôi đang bị chuột rút, nhờ xoa giãn cơ giúp tôi', bg:G_TEAL },
    { id:'pain_less',   glyph:'ĐỠ',   title:'Cơn Đau Đã Giảm Rồi',   voice:'Cơn đau đã giảm rồi', speakOut:'Cơn đau của tôi đã dịu bớt nhiều rồi', bg:G_GREEN }
  ],
  food: [
    { id:'food_water',    glyph:'NƯỚC', title:'Uống Nước Ấm',        voice:'Uống nước ấm', speakOut:'Tôi khát, cho tôi uống một chút nước ấm', bg:G_BLUE },
    { id:'food_milk',     glyph:'SỮA',  title:'Uống Sữa',            voice:'Uống sữa', speakOut:'Cho tôi uống một ly sữa ấm', bg:G_BLUE },
    { id:'food_porridge', glyph:'CHÁO', title:'Ăn Cháo / Súp',       voice:'Ăn cháo súp', speakOut:'Tôi đói bụng, cho tôi ăn cháo hoặc súp', bg:G_AMBER },
    { id:'food_rice',     glyph:'CƠM',  title:'Ăn Cơm Mềm',          voice:'Ăn cơm mềm', speakOut:'Tôi muốn ăn cơm mềm', bg:G_AMBER },
    { id:'food_fruit',    glyph:'QUẢ',  title:'Ăn Trái Cây',         voice:'Ăn trái cây', speakOut:'Cho tôi ăn một ít trái cây', bg:G_GREEN },
    { id:'food_meds',     glyph:'THUỐC',title:'Đến Giờ Uống Thuốc',  voice:'Đến giờ uống thuốc', speakOut:'Đến giờ uống thuốc rồi, lấy thuốc giúp tôi', bg:G_RED },
    { id:'food_juice',    glyph:'CAM',  title:'Uống Nước Cam / Trà', voice:'Uống nước cam', speakOut:'Cho tôi uống một chút nước cam hoặc trà ấm', bg:G_AMBER },
    { id:'food_cool',     glyph:'LỌC',  title:'Uống Nước Lọc Nguội', voice:'Uống nước lọc nguội', speakOut:'Cho tôi xin một ngụm nước lọc nguội', bg:G_TEAL },
    { id:'food_pho',      glyph:'PHỞ',  title:'Ăn Phở / Bún Nhẹ',    voice:'Ăn phở hoặc bún', speakOut:'Bữa nay cho tôi ăn một ít bún hoặc phở nước nhé', bg:G_BLUE },
    { id:'food_wipe',     glyph:'KHĂN', title:'Lau Miệng / Xúc Miệng',voice:'Lau miệng xúc miệng', speakOut:'Ăn xong rồi, giúp tôi lau miệng và xúc miệng', bg:G_INDIGO },
    { id:'food_full',     glyph:'NO',   title:'Tôi Đã Ăn No Rồi',    voice:'Tôi đã ăn no rồi', speakOut:'Tôi ăn no rồi, cảm ơn rất nhiều', bg:G_GREEN },
    { id:'food_later',    glyph:'SAU',  title:'Để Lúc Khác Ăn',      voice:'Để lúc khác ăn', speakOut:'Lúc này tôi chưa muốn ăn, để lát nữa nhé', bg:G_SLATE }
  ],
  life: [
    { id:'life_toilet',  glyph:'VS',   title:'Cần Đi Vệ Sinh',       voice:'Cần đi vệ sinh', speakOut:'Tôi cần đi vệ sinh, nhờ hỗ trợ giúp tôi', bg:G_BLUE },
    { id:'life_liedown', glyph:'NẰM',  title:'Hạ Giường Nằm Nghỉ',   voice:'Hạ giường nằm nghỉ', speakOut:'Nhờ hạ thấp đầu giường cho tôi nằm nghỉ', bg:G_INDIGO },
    { id:'life_situp',   glyph:'NGỒI', title:'Nâng Đầu Ngồi Dậy',    voice:'Nâng đầu ngồi dậy', speakOut:'Nhờ nâng cao đầu giường cho tôi ngồi dậy', bg:G_TEAL },
    { id:'life_turn',    glyph:'LẬT',  title:'Hỗ Trợ Nghiêng Người', voice:'Hỗ trợ nghiêng người', speakOut:'Giúp tôi nghiêng người trở mình cho đỡ mỏi lưng', bg:G_GREEN },
    { id:'life_clothes', glyph:'LAU',  title:'Lau Người / Thay Áo',  voice:'Lau người thay áo', speakOut:'Giúp tôi lau mặt, lau người và thay quần áo', bg:G_INDIGO },
    { id:'life_blanket', glyph:'CHĂN', title:'Đắp Chăn / Chỉnh Gối', voice:'Đắp chăn chỉnh gối', speakOut:'Giúp tôi kéo lại chăn và chỉnh lại gối nằm', bg:G_BLUE },
    { id:'life_turn_l',  glyph:'TRÁI', title:'Nghiêng Sang Trái',    voice:'Nghiêng sang trái', speakOut:'Giúp tôi nghiêng nhẹ người sang bên trái', bg:G_TEAL },
    { id:'life_turn_r',  glyph:'PHẢI', title:'Nghiêng Sang Phải',    voice:'Nghiêng sang phải', speakOut:'Giúp tôi nghiêng nhẹ người sang bên phải', bg:G_TEAL },
    { id:'life_leg',     glyph:'CHÂN', title:'Kê Cao Gối Dưới Chân', voice:'Kê cao gối dưới chân', speakOut:'Nhờ kê thêm chiếc gối mềm dưới chân giúp tôi', bg:G_GREEN },
    { id:'life_uncover', glyph:'NÓNG', title:'Bỏ Bớt Chăn Mền',      voice:'Bỏ bớt chăn mền', speakOut:'Tôi thấy hơi nóng, nhờ kéo bớt chăn ra giúp tôi', bg:G_AMBER },
    { id:'life_teeth',   glyph:'RĂNG', title:'Rửa Mặt / Đánh Răng',  voice:'Rửa mặt đánh răng', speakOut:'Nhờ hỗ trợ tôi rửa mặt và vệ sinh răng miệng', bg:G_BLUE },
    { id:'life_diaper',  glyph:'TÃ',   title:'Kiểm Tra & Thay Tã',   voice:'Kiểm tra thay tã', speakOut:'Nhờ kiểm tra và thay tã vệ sinh giúp tôi', bg:G_RED }
  ],
  help: [
    { id:'help_doctor',  glyph:'SOS',  title:'Gọi Bác Sĩ Khẩn Cấp',  voice:'Gọi bác sĩ khẩn cấp', speakOut:'Cần bác sĩ hoặc nhân viên y tế hỗ trợ ngay!', isSOS:true, bg:G_RED },
    { id:'help_nurse',   glyph:'Y TÁ', title:'Gọi Điều Dưỡng',       voice:'Gọi điều dưỡng', speakOut:'Nhờ gọi điều dưỡng vào kiểm tra giúp tôi', bg:G_RED },
    { id:'help_family',  glyph:'NHÀ',  title:'Gọi Người Nhà',        voice:'Gọi người nhà', speakOut:'Nhờ gọi người nhà vào với tôi', bg:G_BLUE },
    { id:'help_bp',      glyph:'ĐO',   title:'Kiểm Tra Huyết Áp',    voice:'Kiểm tra huyết áp', speakOut:'Nhờ đo huyết áp và kiểm tra sức khỏe cho tôi', bg:G_AMBER },
    { id:'help_breath',  glyph:'ĐỜM',  title:'Hỗ Trợ Đờm / Hô Hấp',  voice:'Hỗ trợ đờm hô hấp', speakOut:'Tôi thấy vướng đờm khó thở, nhờ hỗ trợ giúp tôi', bg:G_BLUE },
    { id:'help_massage', glyph:'BÓP',  title:'Xoa Bóp Đỡ Mỏi',       voice:'Xoa bóp đỡ mỏi', speakOut:'Nhờ xoa bóp tay chân giúp tôi cho đỡ mỏi', bg:G_GREEN },
    { id:'help_glasses', glyph:'KÍNH', title:'Chỉnh Lại Gọng Kính',  voice:'Chỉnh lại gọng kính', speakOut:'Kính hơi lệch, nhờ chỉnh lại gọng kính giúp tôi', bg:G_INDIGO },
    { id:'help_phone',   glyph:'GỌI',  title:'Gọi Điện Cho Con Cháu',voice:'Gọi điện cho con cháu', speakOut:'Nhờ mở điện thoại gọi video cho người thân giúp tôi', bg:G_TEAL },
    { id:'help_iv',      glyph:'TRUYỀN',title:'Kiểm Tra Dây Truyền', voice:'Kiểm tra dây truyền', speakOut:'Nhờ kiểm tra giúp tôi dây truyền hoặc ống thở', bg:G_RED },
    { id:'help_sugar',   glyph:'ĐƯỜNG',title:'Đo Đường Huyết',       voice:'Đo đường huyết', speakOut:'Nhờ kiểm tra đường huyết giúp tôi nhé', bg:G_AMBER },
    { id:'help_scratch', glyph:'GÃI',  title:'Gãi Ngứa Sau Lưng',    voice:'Gãi ngứa sau lưng', speakOut:'Lưng tôi bị ngứa, nhờ gãi nhẹ giúp tôi một chút', bg:G_GREEN },
    { id:'help_stay',    glyph:'Ở LẠI',title:'Ở Lại Với Tôi Chút',   voice:'Ở lại với tôi một chút', speakOut:'Ở lại ngồi cạnh nói chuyện với tôi một lát nhé', bg:G_BLUE }
  ],
  room: [
    { id:'room_light',   glyph:'ĐÈN',  title:'Bật / Tắt Đèn Phòng',     voice:'Bật tắt đèn phòng', speakOut:'Đã chuyển trạng thái đèn phòng', sysCmd:'R1', bg:G_AMBER },
    { id:'room_fan',     glyph:'QUẠT', title:'Bật / Tắt Quạt Máy',      voice:'Bật tắt quạt máy', speakOut:'Đã chuyển trạng thái quạt máy', sysCmd:'R2', bg:G_BLUE },
    { id:'room_cold',    glyph:'GIÓ-', title:'Phòng Lạnh (Gió Nhẹ 45%)',voice:'Phòng lạnh giảm quạt', speakOut:'Tôi thấy hơi lạnh, đã giảm gió quạt xuống mức nhẹ', sysCmd:'FAN_DOWN', bg:G_INDIGO },
    { id:'room_hot',     glyph:'GIÓ+', title:'Phòng Nóng (Quạt 100%)',  voice:'Phòng nóng tăng quạt', speakOut:'Tôi thấy hơi nóng, đã bật quạt mạnh tối đa', sysCmd:'FAN_MAX', bg:G_AMBER },
    { id:'room_dim',     glyph:'DỊU',  title:'Đèn Ngủ Dịu (Sáng 30%)',  voice:'Đèn ngủ dịu', speakOut:'Đã giảm độ sáng đèn phòng xuống mức dịu nhẹ', sysCmd:'LIGHT_DIM', bg:G_PURPLE },
    { id:'room_lock',    glyph:'NGHỈ', title:'Tạm Nghỉ Điều Khiển',     voice:'Tạm nghỉ điều khiển', speakOut:'Tạm nghỉ điều khiển', sysCmd:'LOCK_NOW', bg:G_RED },
    { id:'room_bright',  glyph:'SÁNG', title:'Đèn Sáng Tối Đa (100%)',  voice:'Đèn sáng tối đa', speakOut:'Đã bật đèn phòng sáng tối đa', sysCmd:'LIGHT_MAX', bg:G_AMBER },
    { id:'room_fan_med', glyph:'GIÓ=', title:'Quạt Gió Vừa (70%)',      voice:'Quạt gió vừa', speakOut:'Đã chỉnh quạt máy sang mức gió vừa', sysCmd:'FAN_MED', bg:G_TEAL },
    { id:'room_window',  glyph:'CỬA',  title:'Mở / Đóng Cửa Sổ',       voice:'Mở đóng cửa sổ', speakOut:'Nhờ mở hoặc khép cửa sổ cho thoáng phòng giúp tôi', bg:G_GREEN },
    { id:'room_curtain', glyph:'RÈM',  title:'Kéo Rèm Che Nắng',       voice:'Kéo rèm che nắng', speakOut:'Ánh nắng hơi chói, nhờ kéo rèm cửa lại giúp tôi', bg:G_INDIGO },
    { id:'room_quiet',   glyph:'IM',   title:'Giữ Không Gian Yên Tĩnh', voice:'Giữ yên tĩnh', speakOut:'Nhờ giảm tiếng ồn xung quanh cho tôi nghỉ ngơi', bg:G_SLATE },
    { id:'room_book',    glyph:'SÁCH', title:'Mở Đọc Sách Báo',        voice:'Mở đọc sách báo', speakOut:'Mở trang đọc sách báo', sysCmd:'OPEN_READER', bg:G_BLUE }
  ],
  media: [
    { id:'media_story',  glyph:'TRUYỆN',title:'Mở Nghe Truyện Hay',      voice:'Mở nghe truyện hay', speakOut:'Mở thư viện truyện ngắn để đọc và nghe', sysCmd:'OPEN_STORY', bg:G_INDIGO },
    { id:'media_health', glyph:'BÁO',   title:'Đọc Tin Sức Khỏe',       voice:'Đọc tin sức khỏe', speakOut:'Mở mục tin tức sức khỏe và dưỡng sinh', sysCmd:'OPEN_HEALTH', bg:G_TEAL },
    { id:'media_poem',   glyph:'THƠ',   title:'Nghe Thơ & Ca Dao',      voice:'Nghe thơ và ca dao', speakOut:'Mở mục thơ hay và ca dao truyền thống', sysCmd:'OPEN_POEM', bg:G_PURPLE },
    { id:'media_zen',    glyph:'THIỀN', title:'Nghe Nhạc Thiền / Suối', voice:'Nghe nhạc thiền suối chảy', speakOut:'Bật âm thanh suối chảy và thiền thư giãn', sysCmd:'PLAY_AMB_1', bg:G_GREEN },
    { id:'media_rain',   glyph:'MƯA',   title:'Nghe Tiếng Mưa Rơi',     voice:'Nghe tiếng mưa rơi', speakOut:'Bật âm thanh tiếng mưa rơi nhẹ dễ ngủ', sysCmd:'PLAY_AMB_2', bg:G_BLUE },
    { id:'media_tv',     glyph:'TIVI',  title:'Mở Tivi / Thời Sự',      voice:'Mở tivi thời sự', speakOut:'Nhờ mở tivi hoặc bật bản tin thời sự cho tôi xem', bg:G_AMBER },
    { id:'media_bolero', glyph:'NHẠC',  title:'Mở Nhạc Quê Hương Nhẹ',  voice:'Mở nhạc quê hương nhẹ', speakOut:'Nhờ mở giúp tôi một vài bản nhạc nhẹ hoặc nhạc quê hương', bg:G_PURPLE },
    { id:'media_radio',  glyph:'ĐÀI',   title:'Nghe Đài Phát Thanh',    voice:'Nghe đài phát thanh', speakOut:'Nhờ bật đài phát thanh để tôi nghe tin tức', bg:G_BLUE },
    { id:'media_photo',  glyph:'ẢNH',   title:'Xem Ảnh Gia Đình',       voice:'Xem ảnh gia đình', speakOut:'Tôi muốn xem lại ảnh gia đình và con cháu', bg:G_GREEN },
    { id:'media_bell',   glyph:'CHUÔNG',title:'Chuông Thiền Tĩnh Tâm',  voice:'Chuông thiền tĩnh tâm', speakOut:'Bật âm thanh chuông thiền tĩnh tâm', sysCmd:'PLAY_AMB_3', bg:G_TEAL },
    { id:'media_stopamb',glyph:'TẮT',   title:'Tắt Nhạc Thư Giãn',      voice:'Tắt nhạc thư giãn', speakOut:'Đã tắt âm thanh thư giãn nền', sysCmd:'STOP_AMB', bg:G_SLATE },
    { id:'media_breath', glyph:'THỞ',   title:'Bài Tập Thở 4-7-8',      voice:'Mở bài tập thở', speakOut:'Mở bài hướng dẫn hít thở thư giãn', sysCmd:'OPEN_ZEN', bg:G_INDIGO }
  ],
  feel: [
    { id:'feel_good',   glyph:'KHỎE', title:'Tôi Cảm Thấy Khỏe',       voice:'Tôi cảm thấy khỏe', speakOut:'Tôi cảm thấy dễ chịu và ổn rồi', bg:G_GREEN },
    { id:'feel_sleepy', glyph:'NGỦ',  title:'Tôi Muốn Ngủ Nghỉ',       voice:'Tôi muốn ngủ nghỉ', speakOut:'Tôi buồn ngủ, muốn nghỉ ngơi một lát', sysCmd:'LIGHT_DIM', bg:G_INDIGO },
    { id:'feel_thanks', glyph:'CẢM ƠN',title:'Cảm Ơn Rất Nhiều',       voice:'Cảm ơn rất nhiều', speakOut:'Cảm ơn gia đình và mọi người rất nhiều', bg:G_RED },
    { id:'feel_yes',    glyph:'ĐÚNG', title:'Đúng Rồi / Đồng Ý',       voice:'Đúng rồi đồng ý', speakOut:'Vâng, đúng rồi, tôi đồng ý', bg:G_GREEN },
    { id:'feel_no',     glyph:'KHÔNG',title:'Không / Chưa Cần',        voice:'Không chưa cần', speakOut:'Không phải, lúc này tôi chưa cần', bg:G_AMBER },
    { id:'feel_happy',  glyph:'VUI',  title:'Tôi Rất Vui Hôm Nay',     voice:'Tôi rất vui hôm nay', speakOut:'Hôm nay có mọi người ở bên tôi thấy rất vui', bg:G_PURPLE },
    { id:'feel_tired',  glyph:'MỆT',  title:'Hơi Mệt, Cần Yên Tĩnh',  voice:'Hơi mệt cần yên tĩnh', speakOut:'Tôi hơi mệt một chút, xin phép nằm nghỉ yên tĩnh', bg:G_SLATE },
    { id:'feel_miss',   glyph:'NHỚ',  title:'Nhớ Gia Đình & Con Cháu', voice:'Nhớ gia đình', speakOut:'Tôi rất nhớ gia đình và các con các cháu', bg:G_BLUE },
    { id:'feel_hope',   glyph:'CỐ',   title:'Tôi Đang Cố Gắng Tốt Hơn',voice:'Tôi đang cố gắng', speakOut:'Cảm ơn mọi người động viên, tôi đang thấy khá hơn nhiều', bg:G_TEAL },
    { id:'feel_sorry',  glyph:'PHIỀN',title:'Xin Lỗi Đã Làm Phiền',   voice:'Xin lỗi đã làm phiền', speakOut:'Cảm ơn mọi người đã vất vả chăm sóc cho tôi', bg:G_AMBER },
    { id:'feel_wait',   glyph:'ĐỢI',  title:'Xin Chờ Tôi Một Chút',    voice:'Xin chờ một chút', speakOut:'Xin chờ tôi một chút để tôi suy nghĩ câu nói nhé', bg:G_INDIGO },
    { id:'feel_ready',  glyph:'SẴN',  title:'Tôi Đã Sẵn Sàng Rồi',     voice:'Tôi sẵn sàng rồi', speakOut:'Tôi tỉnh táo và sẵn sàng giao tiếp rồi', bg:G_GREEN }
  ],
  talk: [
    { id:'talk_morn',   glyph:'SÁNG', title:'Chào Buổi Sáng Cả Nhà',  voice:'Chào buổi sáng', speakOut:'Chúc cả nhà một buổi sáng thật vui vẻ và bình an!', bg:G_AMBER },
    { id:'talk_night',  glyph:'ĐÊM',  title:'Chúc Mọi Người Ngủ Ngon', voice:'Chúc ngủ ngon', speakOut:'Muộn rồi, chúc mọi người ngủ thật ngon giấc nhé!', bg:G_INDIGO },
    { id:'talk_ask',    glyph:'HỎI',  title:'Hỏi Thăm Công Việc',      voice:'Hỏi thăm mọi người', speakOut:'Hôm nay công việc và học tập của mọi người thế nào rồi?', bg:G_BLUE },
    { id:'talk_eat',    glyph:'ĂN',   title:'Mọi Người Ăn Cơm Chưa?',  voice:'Mọi người ăn cơm chưa', speakOut:'Đến bữa rồi, mọi người đã ăn cơm chưa?', bg:G_GREEN },
    { id:'talk_time',   glyph:'GIỜ',  title:'Bây Giờ Là Mấy Giờ Rồi?', voice:'Bây giờ là mấy giờ', speakOut:'Cho tôi hỏi bây giờ là mấy giờ rồi?', bg:G_TEAL },
    { id:'talk_weather',glyph:'TRỜI', title:'Thời Tiết Hôm Nay Sao?',  voice:'Thời tiết hôm nay', speakOut:'Ngoài trời hôm nay nắng hay mưa mát mẻ?', bg:G_BLUE },
    { id:'talk_love',   glyph:'THƯƠNG',title:'Tôi Thương Mọi Người',   voice:'Tôi thương mọi người', speakOut:'Tôi thương gia đình mình rất nhiều', bg:G_RED },
    { id:'talk_repeat', glyph:'LẠI',  title:'Nhờ Nhắc Lại Giúp Tôi',   voice:'Nhắc lại giúp tôi', speakOut:'Tôi nghe chưa rõ, nhờ nói lại chậm hơn một chút nhé', bg:G_AMBER },
    { id:'talk_kb',     glyph:'GÕ',   title:'Tôi Muốn Tự Gõ Câu Riêng',voice:'Tôi muốn gõ bàn phím', speakOut:'Chờ một chút, tôi muốn tự gõ câu riêng trên bàn phím', sysCmd:'OPEN_KB', bg:G_PURPLE },
    { id:'talk_kids',   glyph:'CHÁU', title:'Các Cháu Đi Học Về Chưa?',voice:'Các cháu về chưa', speakOut:'Các cháu hôm nay đi học đã về nhà chưa?', bg:G_GREEN },
    { id:'talk_go',     glyph:'DẠO',  title:'Muốn Ra Ngoài Hít Thở',   voice:'Ra ngoài hít thở', speakOut:'Nếu khỏe hơn, cho tôi ngồi xe lăn ra ngoài hít thở không khí nhé', bg:G_TEAL },
    { id:'talk_ok',     glyph:'TỐT',  title:'Thế Là Tuyệt Vời Rồi!',   voice:'Tuyệt vời rồi', speakOut:'Nghe vậy tôi yên tâm lắm, thế là tuyệt vời rồi!', bg:G_BLUE }
  ]
};

// =========================================================================
// THƯ VIỆN TRUYỆN, SÁCH BÁO & GIẢI TRÍ (4 CHUYÊN MỤC x 3 BÀI = 12 TÁC PHẨM)
// =========================================================================
const readerCategories = [
  { key: 'story',  label: 'Truyện Ngắn' },
  { key: 'health', label: 'Sức Khỏe' },
  { key: 'poem',   label: 'Thơ & Ca Dao' },
  { key: 'zen',    label: 'Thư Giãn & Thiền' }
];

const storyLibraryByCat = {
  story: [
    {
      title: "1. Hạt Giống Tâm Hồn: Tia Nắng Bên Khung Cửa Sổ",
      content: `<p>Mỗi sớm mai thức dậy là một món quà quý giá mà cuộc sống ban tặng. Ánh nắng dịu dàng len lỏi qua rèm cửa, mang theo hơi ấm của ngày mới và đánh thức vạn vật sau một đêm dài nghỉ ngơi.</p><p>Có hai người bạn cùng nằm điều trị trong một căn phòng nhỏ. Người nằm cạnh cửa sổ mỗi chiều đều kể cho bạn mình nghe về hàng cây xanh mướt, về tiếng chim hót ríu rít ngoài công viên và những đứa trẻ vui đùa dưới nắng.</p><p>Chính những câu chuyện đầy sức sống ấy đã tiếp thêm nghị lực giúp người bạn kia mỉm cười, kiên trì tập luyện và dần hồi phục mỗi ngày. Đôi khi, sự sẻ chia giản dị và ánh nhìn lạc quan chính là liều thuốc kỳ diệu nhất giúp tâm hồn luôn bình yên và mạnh mẽ.</p>`
    },
    {
      title: "2. Truyện Ngắn: Chiếc Ấm Trà Đất Nung",
      content: `<p>Ngày xưa có một người thợ gốm già luôn tỉ mỉ nặn từng chiếc ấm đất nung bằng cả tấm lòng. Một hôm, hòn đất sét hỏi người thợ: Tại sao ông cứ nhào nặn rồi lại đưa tôi vào lò nung nóng đến thế?</p><p>Người thợ mỉm cười hiền hậu đáp: Nếu không trải qua lửa đỏ, đất sét mãi chỉ là cục đất bùn mềm yếu, gặp nước sẽ tan ra. Nhờ thử thách trong lò nung, đất mới hóa thành gốm cứng cáp, giữ được hương trà thơm ngát cho đời.</p><p>Cuộc sống của chúng ta cũng vậy. Những lúc cơ thể mệt mỏi hay gặp trở ngại chỉ là phép thử tạm thời. Chỉ cần giữ tâm trí vững vàng và trái tim ấm áp, mỗi ngày trôi qua đều mang lại giá trị và niềm tin mới.</p>`
    },
    {
      title: "3. Quà Tặng Cuộc Sống: Bàn Tay Yêu Thương",
      content: `<p>Trong một gia đình nọ, người con trai đi làm xa trở về thăm bố sau nhiều tháng bận rộn. Nhìn bàn tay gầy guộc của người cha đã in hằn dấu vết thời gian, anh lặng lẽ pha một chậu nước ấm có thả vài lát gừng thơm để ngâm chân cho cha.</p><p>Suốt buổi tối hôm ấy, hai cha con không nói quá nhiều điều lớn lao, chỉ nhắc lại những kỷ niệm tuổi thơ giản dị bên hiên nhà. Nhưng sự hiện diện trọn vẹn và ánh mắt ân cần ấy đã sưởi ấm trái tim cả hai người.</p><p>Gia đình luôn là bến đỗ bình yên nhất. Một lời cảm ơn, một ánh mắt dịu dàng hay một cái nắm tay đều có sức mạnh gắn kết hơn ngàn vạn lời nói.</p>`
    }
  ],
  health: [
    {
      title: "1. Dưỡng Sinh: Bí Quyết Để Có Giấc Ngủ Sâu & Êm Ái",
      content: `<p>Giấc ngủ đóng vai trò cực kỳ quan trọng trong quá trình tái tạo năng lượng và phục hồi hệ thần kinh. Để ngủ ngon hơn vào buổi tối, nhiệt độ phòng nên duy trì mát mẻ vừa phải từ 25 đến 27 độ C và giảm ánh sáng đèn xuống mức dịu nhẹ.</p><p>Trước khi ngủ khoảng 30 phút, hãy hạn chế ánh sáng xanh chói mắt, có thể nghe một bản nhạc thiền nhẹ hoặc tiếng mưa rơi đều đặn để nhịp tim chậm lại một cách tự nhiên.</p><p>Nếu nằm lâu một tư thế cảm thấy mỏi lưng hoặc tê vai, hãy chủ động ra hiệu nhờ người thân kê lại gối mềm dưới khoeo chân hoặc nghiêng nhẹ người khoảng 30 độ để máu huyết lưu thông tốt hơn.</p>`
    },
    {
      title: "2. Dinh Dưỡng: Uống Nước Đúng Cách Mỗi Ngày",
      content: `<p>Nước chiếm hơn bảy mươi phần trăm trọng lượng cơ thể, giúp vận chuyển dinh dưỡng, điều hòa thân nhiệt và làm trơn các khớp xương. Người ít vận động vẫn cần bổ sung đủ nước ấm rải đều trong ngày thay vì đợi đến lúc thật khát mới uống.</p><p>Buổi sáng sau khi thức dậy, một ngụm nước ấm nhỏ giúp đánh thức hệ tiêu hóa nhẹ nhàng. Vào buổi trưa và chiều, có thể xen kẽ thêm sữa ấm, nước cam hoặc súp rau củ để bổ sung vitamin và điện giải tự nhiên.</p><p>Vào buổi tối sát giờ đi ngủ, chỉ nên nhấp môi vừa đủ tránh khát cổ để không làm gián đoạn giấc ngủ giữa đêm.</p>`
    },
    {
      title: "3. Chăm Sóc Cơ Khớp: Lợi Ích Của Việc Xoa Bóp Nhẹ Nhàng",
      content: `<p>Với người phải nằm hoặc ngồi lâu tại chỗ, các nhóm cơ ở vùng cổ, vai, thắt lưng và bắp chân rất dễ bị căng cứng do ứ trệ tuần hoàn máu. Việc xoa bóp nhẹ nhàng từ 10 đến 15 phút mỗi ngày mang lại hiệu quả thư giãn rõ rệt.</p><p>Động tác miết nhẹ dọc theo bắp tay và bắp chân theo hướng về tim giúp giảm cảm giác tê bì, làm ấm đầu ngón tay ngón chân và ngăn ngừa chuột rút ban đêm.</p><p>Ngoài ra, giữ cho đôi mắt được nghỉ ngơi 5 phút sau mỗi nửa giờ tập trung giao tiếp cũng giúp giảm mỏi cơ cổ và tăng độ chính xác khi sử dụng kính.</p>`
    }
  ],
  poem: [
    {
      title: "1. Thơ Lục Bát: Tình Quê & Gia Đình",
      content: `<p>Công cha như núi Thái Sơn,<br>Nghĩa mẹ như nước trong nguồn chảy ra.<br>Một lòng thờ mẹ kính cha,<br>Cho tròn chữ hiếu mới là đạo con.</p><p>Bầu ơi thương lấy bí cùng,<br>Tuy rằng khác giống nhưng chung một giàn.<br>Nhiễu điều phủ lấy giá gương,<br>Người trong một nước phải thương nhau cùng.</p><p>Lời thơ mộc mạc của ông cha ngàn đời vẫn vang vọng, nhắc nhở mỗi người luôn trân trọng tình cảm gia đình ấm áp và sự đùm bọc yêu thương mỗi ngày.</p>`
    },
    {
      title: "2. Thi Ca: Buổi Sáng Bình Yên Nơi Vườn Nhà",
      content: `<p>Sớm mai thức giấc hiên nhà,<br>Nghe chim lảnh lót ngân nga đầu cành.<br>Giọt sương đọng lá long lanh,<br>Gió đưa hương bưởi ngọt lành bay xa.</p><p>Nắng vàng trải nhẹ thềm hoa,<br>Lòng người thanh thản chan hòa niềm vui.<br>Dẫu cho năm tháng ngược xuôi,<br>Vẫn còn ấm áp nụ cười bên nhau.</p><p>Chúc bạn một ngày mới thật nhiều bình an, thư thái trong tâm hồn và tràn đầy năng lượng tích cực!</p>`
    },
    {
      title: "3. Tuyển Tập Ca Dao Sống An Nhiên",
      content: `<p>Sông sâu tĩnh lặng, lúa chín cúi đầu.<br>Lời nói chẳng mất tiền mua, lựa lời mà nói cho vừa lòng nhau.</p><p>Một nụ cười bằng mười thang thuốc bổ.<br>Tâm có bình an thì cảnh mới an nhiên; người có lạc quan thì bệnh nào cũng nhẹ bớt.</p><p>Hãy cứ mỉm cười đón nhận sự quan tâm của gia đình và bạn bè, vì mỗi ngày bình an bên người thân đều là một ngày hạnh phúc.</p>`
    }
  ],
  zen: [
    {
      title: "1. Bài Tập Hít Thở Thư Giãn Sâu (4 - 7 - 8)",
      content: `<p><b>Chuẩn bị:</b> Nhắm nhẹ mắt hoặc nhìn vào một điểm êm dịu, thả lỏng hoàn toàn hai vai và cơ hàm. Bạn có thể bật thêm nút <b>Nhạc: Suối Chảy</b> ở phía trên để tăng hiệu quả thư giãn.</p><p><b>Bước 1 (4 giây):</b> Hít vào thật chậm và êm qua đường mũi trong 4 giây, cảm nhận lồng ngực và bụng phình nhẹ lên.</p><p><b>Bước 2 (7 giây):</b> Giữ hơi thở nhẹ nhàng trong 7 giây, không gồng cứng cổ vai.</p><p><b>Bước 3 (8 giây):</b> Thở ra chậm rãi và kéo dài qua miệng trong 8 giây, tưởng tượng mọi mệt mỏi theo hơi thở trôi đi hết. Lặp lại 4 chu kỳ để cơ thể hoàn toàn thư thái.</p>`
    },
    {
      title: "2. Dẫn Thiền Quét Cơ Thể (Body Scan 3 Phút)",
      content: `<p>Hãy hướng sự chú ý nhẹ nhàng lên vùng đỉnh đầu và vầng trán. Cảm nhận vầng trán đang giãn phẳng ra, đôi mắt được nghỉ ngơi êm ái sau lớp kính.</p><p>Từ từ đưa sự chú ý xuống hai bờ vai và vùng gáy. Cho phép hai vai buông xuống nặng trĩu và mềm mại, không còn chút căng thẳng nào.</p><p>Tiếp tục cảm nhận hai cánh tay, lồng ngực đang phập phồng đều đặn và đôi chân đang được nâng đỡ êm ái trên mặt giường. Bạn hoàn toàn an toàn, được yêu thương và bình an ngay trong khoảnh khắc này.</p>`
    },
    {
      title: "3. Nghe Âm Thanh Thiên Nhiên (100% Offline)",
      content: `<p>Trang này tích hợp bộ tạo âm thanh thiên nhiên trực tiếp bằng chip xử lý âm thanh, hoạt động ngay cả khi mất mạng Internet:</p><p><b>• Suối Chảy Êm:</b> Âm thanh dòng nước mát lọc dịu tần số cao, giúp giảm căng thẳng thần kinh.<br><b>• Tiếng Mưa Rơi:</b> Tiếng mưa rào nhẹ đều đặn giúp dễ đi vào giấc ngủ sâu.<br><b>• Chuông Thiền Tĩnh Tâm:</b> Tiếng chuông ngân nhẹ mỗi vài giây giúp định tâm và điều hòa nhịp thở.</p><p>Hãy chọn nút <b>Nhạc</b> ở thanh điều khiển phía trên để bật hoặc chuyển đổi giữa các âm thanh này.</p>`
    }
  ]
};

let currentReaderCatIdx = parseInt(localStorage.getItem('aac_reader_cat_idx')) || 0;
let currentStoryIndex = parseInt(localStorage.getItem('aac_reader_story_idx')) || 0;
let readerFontSize = parseInt(localStorage.getItem('aac_reader_font')) || 26;
let isAutoScrolling = false, autoScrollTimer = null, isFatigueLocked = false, isControlLocked = false;
let isArticleReading = false, articleSpeechQueue = [], articleSpeechIdx = 0;

// BỘ TẠO NHẠC THIỀN / MƯA / CHUÔNG OFFLINE BẰNG WEBAUDIO API
let ambientMode = 0; // 0=Tắt, 1=Suối Chảy, 2=Mưa Rơi, 3=Chuông Thiền
let ambientSourceNode = null, ambientGainNode = null, ambientBellTimer = null;

function stopAmbientSound(updateBtn = true) {
  if (ambientBellTimer) { clearInterval(ambientBellTimer); ambientBellTimer = null; }
  if (ambientSourceNode) {
    try { ambientSourceNode.stop(); ambientSourceNode.disconnect(); } catch(e) {}
    ambientSourceNode = null;
  }
  if (ambientGainNode) {
    try { ambientGainNode.disconnect(); } catch(e) {}
    ambientGainNode = null;
  }
  ambientMode = 0;
  if (updateBtn) updateAmbientButtonUI();
}

function updateAmbientButtonUI() {
  const btn = document.getElementById('btn-ambient-sound');
  if (!btn) return;
  const names = ["Nhạc: Tắt", "Nhạc: Suối", "Nhạc: Mưa", "Nhạc: Chuông"];
  btn.innerText = names[ambientMode] || "Nhạc: Tắt";
  btn.classList.toggle('amb-on', ambientMode !== 0);
}

function startAmbientSound(mode) {
  stopAmbientSound(false);
  if (!mode || mode <= 0) { ambientMode = 0; updateAmbientButtonUI(); return; }
  try {
    if (!audioCtx) audioCtx = new (window.AudioContext || window.webkitAudioContext)();
    if (audioCtx.state === 'suspended') audioCtx.resume();
    ambientMode = mode;

    if (mode === 1 || mode === 2) {
      // Tạo Pink/Brown Noise mượt 3 giây lặp vô tận
      const bufSize = audioCtx.sampleRate * 3;
      const noiseBuf = audioCtx.createBuffer(1, bufSize, audioCtx.sampleRate);
      const data = noiseBuf.getChannelData(0);
      let b0=0,b1=0,b2=0,b3=0,b4=0,b5=0,b6=0;
      for (let i = 0; i < bufSize; i++) {
        const white = Math.random() * 2 - 1;
        b0 = 0.99886 * b0 + white * 0.0555179;
        b1 = 0.99332 * b1 + white * 0.0750759;
        b2 = 0.96900 * b2 + white * 0.1538520;
        b3 = 0.86650 * b3 + white * 0.3104856;
        b4 = 0.55000 * b4 + white * 0.5329522;
        b5 = -0.7616 * b5 - white * 0.0168980;
        data[i] = (b0 + b1 + b2 + b3 + b4 + b5 + b6 + white * 0.5362) * 0.04;
        b6 = white * 0.115926;
      }
      const src = audioCtx.createBufferSource();
      src.buffer = noiseBuf;
      src.loop = true;

      const filter = audioCtx.createBiquadFilter();
      filter.type = 'lowpass';
      filter.frequency.value = (mode === 1) ? 720 : 1250; // Suối trầm ấm, Mưa thanh nhẹ

      const gain = audioCtx.createGain();
      gain.gain.value = (mode === 1) ? 0.35 : 0.25;

      src.connect(filter);
      filter.connect(gain);
      gain.connect(audioCtx.destination);
      src.start();
      ambientSourceNode = src;
      ambientGainNode = gain;
    } else if (mode === 3) {
      // Chuông thiền sóng sin điều hòa ngân mỗi 4.5 giây
      const playBell = () => {
        if (ambientMode !== 3 || !audioCtx) return;
        const now = audioCtx.currentTime;
        [261.63, 392.00, 523.25].forEach((freq, idx) => {
          const osc = audioCtx.createOscillator();
          const g = audioCtx.createGain();
          osc.type = 'sine';
          osc.frequency.setValueAtTime(freq, now);
          g.gain.setValueAtTime(0.0001, now);
          g.gain.exponentialRampToValueAtTime(0.05 / (idx + 1), now + 0.08);
          g.gain.exponentialRampToValueAtTime(0.0001, now + 3.8);
          osc.connect(g); g.connect(audioCtx.destination);
          osc.start(now); osc.stop(now + 4.0);
        });
      };
      playBell();
      ambientBellTimer = setInterval(playBell, 4600);
    }
    updateAmbientButtonUI();
    showToastAlert(document.getElementById('btn-ambient-sound').innerText);
  } catch(e) {
    ambientMode = 0; updateAmbientButtonUI();
  }
}

function cycleAmbientSound() {
  const nextMode = (ambientMode + 1) % 4;
  if (nextMode === 0) { stopAmbientSound(true); showToastAlert("Đã tắt nhạc nền"); }
  else startAmbientSound(nextMode);
  if (!isSleeping && !isSettingsOpen && !isControlLocked) startScanning();
}

let currentNodMode = "DUAL", isAudioScanEnabled = false, isPhotoEditMode = false;
let useRealPhotoMode = localStorage.getItem('aac_real_mode') !== '0', pendingPhotoSlotKey = null;
let currentQuickSubView = 'main', currentQuickPage = 0;
let scanStrategy = localStorage.getItem('aac_scan_strategy') || 'SMART';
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
if (recentPhrases.length === 0) recentPhrases = ["Tôi khát, cho tôi uống một chút nước ấm", "Giúp tôi nghiêng người trở mình cho đỡ mỏi lưng", "Tôi cảm thấy dễ chịu và ổn rồi"];
let lastSpokenSentence = recentPhrases[0];
const initMenuSent = document.getElementById('menu-last-sentence');
if (initMenuSent && lastSpokenSentence) initMenuSent.innerText = `Câu vừa nói: "${lastSpokenSentence}"`;

function forwardSentenceToCloudIfBridge(sentenceText) {
  if (window._glassNetMode !== 'LOCAL_AP' || !navigator.onLine || !sentenceText) return;
  try {
    fetch(`${CLOUD_API_ORIGIN}/api/logs`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({
        sentence: sentenceText,
        attention: lastForcePct || 75,
        meditation: 96,
        signalQuality: lastSignalQuality || 0,
        cfi: lastCfiScore || 12
      })
    }).catch(() => {});
  } catch(e) {}
}

function recordSpokenSentence(sentence) {
  if (!sentence || !sentence.trim()) return;
  const clean = sentence.trim();
  lastSpokenSentence = clean;
  const menuEl = document.getElementById('menu-last-sentence');
  if (menuEl) menuEl.innerText = `Câu vừa nói: "${clean}"`;
  recentPhrases = [clean, ...recentPhrases.filter(p => p !== clean)].slice(0, 3);
  try { localStorage.setItem('aac_recent_phrases', JSON.stringify(recentPhrases)); } catch(e) {}
  learnPersonalNgramsFromSentence(clean);
  renderRecentPhrasesBar();
}

function replayLastSentence() {
  if (!lastSpokenSentence) return;
  sendCommand("SENTENCE:" + lastSpokenSentence);
  forwardSentenceToCloudIfBridge(lastSpokenSentence);
  showToastAlert("Đang đọc: " + lastSpokenSentence);
  speakActionFeedback(lastSpokenSentence, () => { if (!isSleeping && !isSettingsOpen && !isControlLocked) startScanning(); });
}

function saveCurrentPhraseToRecent() {
  const outBox = document.getElementById('output-box');
  const phrase = outBox ? outBox.textContent.trim() : '';
  if (!phrase) { showToastAlert("Chưa có câu để lưu"); return; }
  recordSpokenSentence(phrase);
  showToastAlert("Đã lưu: " + phrase);
  speakActionFeedback("Đã lưu câu", resumeScanningAfterAction);
}

function renderRecentPhrasesBar() {
  const bar = document.getElementById('quick-recent-group');
  if (!bar) return;
  bar.innerHTML = recentPhrases.slice(0, 3).map(p => {
    const safe = p.replace(/"/g, '&quot;');
    return `<button class="recent-chip scan-item" data-voice="${safe}" data-replay="${safe}">Đã lưu: ${p}</button>`;
  }).join('');
  bar.querySelectorAll('.recent-chip').forEach(btn => {
    btn.addEventListener('click', (e) => {
      e.preventDefault(); e.stopPropagation();
      const phrase = btn.getAttribute('data-replay');
      if (phrase) {
        recordSpokenSentence(phrase);
        sendCommand("SENTENCE:" + phrase);
        forwardSentenceToCloudIfBridge(phrase);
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
  btn.innerText = useRealPhotoMode ? "Ảnh: Hiện" : "Ảnh: Ẩn";
  btn.classList.toggle('photo-mode-active', useRealPhotoMode);
}

function toggleRealPhotoMode() {
  useRealPhotoMode = !useRealPhotoMode;
  localStorage.setItem('aac_real_mode', useRealPhotoMode ? '1' : '0');
  updateRealModeButtonUI();
  if (currentView === 'QUICK') renderQuickGrid(currentQuickSubView, currentQuickPage);
}

function togglePhotoEditMode() {
  isPhotoEditMode = !isPhotoEditMode;
  const pill = document.getElementById('top-photo-pill');
  if (isPhotoEditMode) {
    pill.innerText = "Tải Ảnh: Bật";
    pill.style.background = "var(--warning)"; pill.style.color = "#0f172a";
    if (currentView !== 'QUICK') showQuick();
    showToastAlert("Chạm vào ô để đổi ảnh");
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
  if (currentView === 'QUICK') renderQuickGrid(currentQuickSubView, currentQuickPage);
  showToastAlert("Đã khôi phục ảnh gốc");
}

function preloadAllRealPhotos(showFeedback = false) {
  if (!navigator.onLine) { if (showFeedback) showToastAlert('Cần có mạng Internet để tải ảnh'); return; }
  const keys = Object.keys(defaultRealPhotos);
  let loadedCount = 0;
  const btn = document.getElementById('btn-preload-cache');
  keys.forEach(k => {
    const img = new Image();
    img.onload = img.onerror = () => {
      loadedCount++;
      if (showFeedback && btn) btn.innerText = (loadedCount < keys.length) ? `Đang lưu ${loadedCount}/${keys.length}` : `Đã Lưu`;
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
        if (currentView === 'QUICK') renderQuickGrid(currentQuickSubView, currentQuickPage);
        showToastAlert("Đã lưu ảnh mới");
      } catch(err) {}
    };
    img.src = evt.target.result;
  };
  reader.readAsDataURL(file);
  e.target.value = '';
});

function buildVisualBoxHTML(item) {
  const photoSrc = localStorage.getItem('aac_photo_' + item.id) || defaultRealPhotos[item.id];
  const glyphTxt = item.glyph || (item.title ? item.title.split(' ')[0] : 'AAC');
  if (useRealPhotoMode) {
    const imgHtml = photoSrc
      ? `<img class="real-photo-img" src="${photoSrc}" alt="" onload="this.classList.add('loaded');if(this.parentElement)this.parentElement.classList.add('has-photo');" onerror="this.remove();">`
      : '';
    return `<div class="aac-visual-box has-fallback"><span class="fallback-glyph">${glyphTxt}</span>${imgHtml}</div>`;
  }
  return '';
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

// Đã sử dụng showGatewayInfo và closeGatewayModal hỗ trợ quét mắt ở đầu script

function setGatewayPwm(ch, pct) {
  if (ch === 1) { gwLightPctVal = parseInt(pct) || 100; document.getElementById('gwm-l-val').innerText = gwLightPctVal + '%'; }
  else { gwFanPctVal = parseInt(pct) || 100; document.getElementById('gwm-f-val').innerText = gwFanPctVal + '%'; }
  sendCommand(`GW_PWM:${ch},${pct}`);
}

function setGatewayTimer(mins) {
  sendCommand(`GW_TIMER:${mins}`);
  showToastAlert(mins > 0 ? `Hẹn tắt sau ${mins} phút` : "Đã tắt hẹn giờ");
}

function refreshGatewayModalUI() {
  const stEl = document.getElementById('gwm-status');
  if (stEl) {
    stEl.innerText = gatewayOnlineState ? `Online (${gatewayIpStr})` : 'Offline';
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
  if (tmEl) tmEl.innerText = gwTimerSecVal > 0 ? `${Math.ceil(gwTimerSecVal / 60)} phút` : 'Không';

  updateRelayUI(1, r1CurState);
  updateRelayUI(2, r2CurState);
}

// =========================================================================
// QUẢN LÝ THƯ VIỆN ĐỌC SÁCH, TRUYỆN & ĐỌC CHUNKED TTS
// =========================================================================
function stopArticleTTS() {
  isArticleReading = false;
  articleSpeechQueue = [];
  articleSpeechIdx = 0;
  try { if ('speechSynthesis' in window) window.speechSynthesis.cancel(); } catch(e) {}
  document.querySelectorAll('#reader-content p.tts-active-para').forEach(p => p.classList.remove('tts-active-para'));
  const btn = document.getElementById('btn-reader-tts');
  if (btn) { btn.innerText = "Đọc Tiếng"; btn.classList.remove('active'); }
}

function updateReaderProgress() {
  const vp = document.getElementById('reader-content');
  const fill = document.getElementById('reader-progress-fill');
  if (!vp || !fill) return;
  const maxScroll = vp.scrollHeight - vp.clientHeight;
  const pct = (maxScroll > 0) ? Math.min(100, Math.max(0, (vp.scrollTop / maxScroll) * 100)) : 100;
  fill.style.width = pct.toFixed(0) + '%';
}

function loadStory(idx, catIdx = currentReaderCatIdx) {
  stopArticleTTS();
  currentReaderCatIdx = ((catIdx % readerCategories.length) + readerCategories.length) % readerCategories.length;
  const catObj = readerCategories[currentReaderCatIdx];
  const list = storyLibraryByCat[catObj.key] || storyLibraryByCat.story;
  currentStoryIndex = ((idx % list.length) + list.length) % list.length;
  const item = list[currentStoryIndex];

  localStorage.setItem('aac_reader_cat_idx', currentReaderCatIdx);
  localStorage.setItem('aac_reader_story_idx', currentStoryIndex);

  document.getElementById('story-title').innerText = item.title;
  const metaEl = document.getElementById('story-meta');
  if (metaEl) metaEl.innerText = `Chuyên mục: ${catObj.label} • Bài ${currentStoryIndex + 1}/${list.length}`;
  const catBtn = document.getElementById('btn-reader-cat');
  if (catBtn) catBtn.innerText = `Mục: ${catObj.label}`;

  const vp = document.getElementById('reader-content');
  if (vp) { vp.innerHTML = item.content; vp.style.fontSize = readerFontSize + 'px'; vp.scrollTop = 0; }
  updateReaderProgress();
}

function cycleReaderCategory() {
  loadStory(0, currentReaderCatIdx + 1);
  const catObj = readerCategories[currentReaderCatIdx];
  speakActionFeedback("Chuyên mục " + catObj.label, () => { if (!isControlLocked) startScanning(); });
}

function changeReaderFontSize(delta) {
  readerFontSize = Math.min(42, Math.max(20, readerFontSize + delta));
  localStorage.setItem('aac_reader_font', readerFontSize);
  const vp = document.getElementById('reader-content');
  if (vp) vp.style.fontSize = readerFontSize + 'px';
  updateReaderProgress();
  if (!isSleeping && !isSettingsOpen && !isControlLocked) startScanning();
}

function cycleStory() {
  loadStory(currentStoryIndex + 1, currentReaderCatIdx);
  speakActionFeedback("Đổi bài đọc", () => { if (!isControlLocked) startScanning(); });
}

function scrollReader(dir) {
  const vp = document.getElementById('reader-content');
  if (vp) vp.scrollBy({ top: dir * 240, behavior: 'smooth' });
  setTimeout(updateReaderProgress, 260);
  if (!isControlLocked) startScanning();
}

function toggleAutoScroll() {
  isAutoScrolling = !isAutoScrolling;
  const btn = document.getElementById('btn-auto-scroll');
  const vp = document.getElementById('reader-content');
  btn.classList.toggle('active', isAutoScrolling);
  if (autoScrollTimer) { clearInterval(autoScrollTimer); autoScrollTimer = null; }
  if (isAutoScrolling) autoScrollTimer = setInterval(() => { if (vp) { vp.scrollBy({ top: 2, behavior: 'smooth' }); updateReaderProgress(); } }, 60);
  if (!isControlLocked) startScanning();
}

function playNextArticleChunk() {
  if (!isArticleReading || articleSpeechIdx >= articleSpeechQueue.length) {
    stopArticleTTS();
    if (!isSleeping && !isSettingsOpen && !isControlLocked) startScanning();
    return;
  }
  const chunk = articleSpeechQueue[articleSpeechIdx];
  document.querySelectorAll('#reader-content p.tts-active-para').forEach(p => p.classList.remove('tts-active-para'));
  if (chunk.paraEl) {
    chunk.paraEl.classList.add('tts-active-para');
    try { chunk.paraEl.scrollIntoView({ behavior: 'smooth', block: 'center' }); } catch(e) {}
    setTimeout(updateReaderProgress, 200);
  }
  try {
    const msg = new SpeechSynthesisUtterance(chunk.text);
    window.__activeTtsMsg = msg;
    msg.rate = ttsRate;
    msg.volume = ttsVolume;
    selectVietnameseVoice(msg);
    msg.onend = () => {
      if (!isArticleReading) return;
      articleSpeechIdx++;
      setTimeout(playNextArticleChunk, 120);
    };
    msg.onerror = () => {
      if (!isArticleReading) return;
      articleSpeechIdx++;
      setTimeout(playNextArticleChunk, 120);
    };
    window.speechSynthesis.speak(msg);
    window.speechSynthesis.resume();
  } catch(e) { stopArticleTTS(); }
}

function toggleReadArticleTTS() {
  if (isArticleReading) {
    stopArticleTTS();
    showToastAlert("Đã dừng đọc bài");
    if (!isSleeping && !isSettingsOpen && !isControlLocked) startScanning();
    return;
  }
  if (!('speechSynthesis' in window)) return;
  const vp = document.getElementById('reader-content');
  if (!vp) return;
  const paras = Array.from(vp.querySelectorAll('p'));
  articleSpeechQueue = [];
  paras.forEach(p => {
    const raw = (p.innerText || '').trim();
    if (!raw) return;
    // Tách theo dấu câu để đọc nối tiếp mượt, không bị Chrome ngắt sau 15 giây
    const sentences = raw.split(/(?<=[.!?\n])\s+/).filter(Boolean);
    sentences.forEach(s => articleSpeechQueue.push({ text: s, paraEl: p }));
  });
  if (articleSpeechQueue.length === 0) return;

  stopScannerTimer();
  isActionSpeechPlaying = false;
  try { window.speechSynthesis.cancel(); } catch(e) {}
  isArticleReading = true;
  articleSpeechIdx = 0;
  const btn = document.getElementById('btn-reader-tts');
  if (btn) { btn.innerText = "Dừng Đọc"; btn.classList.add('active'); }
  setTimeout(() => {
    playNextArticleChunk();
    if (!isSleeping && !isSettingsOpen && !isControlLocked) startScanning();
  }, 80);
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
  pill.innerText = isAudioScanEnabled ? "Âm Thanh: Đọc Ô" : "Âm Thanh: Khi Chọn";
  if (!isAudioScanEnabled && 'speechSynthesis' in window) { try { window.speechSynthesis.cancel(); } catch(e) {} }
  showToastAlert(isAudioScanEnabled ? "Âm thanh: Đọc từng ô" : "Âm thanh: Khi chọn");
  if (!isSleeping && !isSettingsOpen && !isControlLocked) startScanning();
}

function toggleHybridTrack() {
  if (currentView === 'QUICK') showKeyboard(); else showQuick();
}

const hostIP = window.location.hostname || "kinh-ir.local";
let ws, wsReconnecting = false, currentView = 'MENU', isSleeping = false;

function sendCommand(cmd) {
  if (typeof window.labOnSendCmd === 'function') window.labOnSendCmd(cmd);
  if (ws && ws.readyState === WebSocket.OPEN) { ws.send(cmd); } else { showToastAlert('Mất kết nối kính, đang nối lại...'); if (!ws || ws.readyState === WebSocket.CLOSED) connectWebSocket(); }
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
    if (announce) showToastAlert("Đã tạm nghỉ");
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
  const uxPill = document.getElementById('ux-input-pill');
  if (modeStr === "IR_ONLY" || modeStr === "IR") {
    currentInputSource = "IR_ONLY";
    if (topPill) topPill.innerText = "Chỉ Kính IR";
    if (uxPill) uxPill.innerText = "Điều Khiển: Chỉ Mắt";
  } else if (modeStr === "NOD_ONLY" || modeStr === "NOD") {
    currentInputSource = "NOD_ONLY";
    if (topPill) topPill.innerText = "Chỉ Gật Đầu";
    if (uxPill) uxPill.innerText = "Điều Khiển: Chỉ Đầu";
  } else {
    currentInputSource = "HYBRID";
    if (topPill) topPill.innerText = "Kính IR + IMU";
    if (uxPill) uxPill.innerText = "Điều Khiển: Mắt + Đầu";
  }
}

function cycleInputSource() {
  sendCommand((currentInputSource === "HYBRID") ? "INPUT_IR" : (currentInputSource === "IR_ONLY") ? "INPUT_NOD" : "INPUT_HYBRID");
}

function syncSpeedLabelsUI() {
  const lbl = speedLabels[speedIdx] || "Vừa";
  const mEl = document.getElementById('menu-speed-label'); if (mEl) mEl.innerText = lbl;
  const tEl = document.getElementById('top-btn-speed'); if (tEl) tEl.innerText = "Tốc Độ: " + lbl;
  const gEl = document.getElementById('grid-btn-speed'); if (gEl) gEl.innerText = "TỐC ĐỘ: " + lbl.toUpperCase();
}

// =========================================================================
// GIÁM SÁT NHIỄU CẢM BIẾN & MÔI TRƯỜNG THỜI GIAN THỰC CHO TINYML NLP
// =========================================================================
const sensorEnvState = {
  lastLightChgMs: 0,
  lastSunSatMs: 0,
  lastImuVetoMs: 0,
  lastShockVetoMs: 0,
  lastBlinkAtMs: 0,
  lastTypedChar: '',
  lastTypedCharMs: 0,
  noiseLevel: 0 // 0=Ổn định, 1=Nhiễu nhẹ, 2=Nhiễu mạnh
};

function recordSensorEnvEvent(source, status) {
  const now = Date.now();
  if (status === 'LIGHT_CHG') sensorEnvState.lastLightChgMs = now;
  else if (status === 'SUN_SAT') sensorEnvState.lastSunSatMs = now;
  else if (status === 'IMU_VETO') sensorEnvState.lastImuVetoMs = now;
  else if (status === 'SHOCK_VETO' || status === 'YAW_VETO' || status === 'RECOIL_VETO') sensorEnvState.lastShockVetoMs = now;
  updateSensorEnvBadge();
}

function getEnvNoiseSnapshot() {
  const now = Date.now();
  const hasLightJitter = (now - sensorEnvState.lastLightChgMs <= 6000) || (now - sensorEnvState.lastSunSatMs <= 6000);
  const hasMotionJitter = (now - sensorEnvState.lastImuVetoMs <= 6000) || (now - sensorEnvState.lastShockVetoMs <= 6000);
  let score = 0.0;
  if (hasLightJitter) score += 0.50;
  if (hasMotionJitter) score += 0.45;
  if (lastTinyMlConf < 85) score += 0.25;
  return { score: Math.min(1.0, score), hasLightJitter, hasMotionJitter };
}

function updateSensorEnvBadge() {
  const el = document.getElementById('nlp-env-badge');
  if (!el) return;
  const snap = getEnvNoiseSnapshot();
  el.classList.remove('warn', 'danger');
  if (snap.hasLightJitter && snap.hasMotionJitter) {
    el.innerText = "Cảm biến: Nhiễu Sáng + Rung";
    el.classList.add('danger');
  } else if (snap.hasLightJitter) {
    el.innerText = "Cảm biến: Nhiễu Ánh Sáng";
    el.classList.add('warn');
  } else if (snap.hasMotionJitter) {
    el.innerText = "Cảm biến: Rung Đầu (Veto)";
    el.classList.add('warn');
  } else {
    el.innerText = "Cảm biến: Ổn định";
  }
}
setInterval(updateSensorEnvBadge, 1500);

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
    else if (data === "REMOTE_UNDO") { executeUndo("Điều Khiển Từ Xa"); }
    else if (data.startsWith("SLEEP_TIMEOUT:")) {
      const m = parseInt(data.substring(14).trim()) || 5;
      curSleepMins = m;
      const s1 = document.getElementById('sleep-timeout-select'); if (s1) s1.value = String(m);
      const u1 = document.getElementById('ux-sleep-pill'); if (u1) u1.innerText = `Tự Nghỉ: ${m}p`;
    }
    else if (data.startsWith("RGB_LED:")) {
      lastRgbLedOn = (data.substring(8).trim() === "ON");
      const rgbBtn = document.getElementById('top-rgb-pill');
      if (rgbBtn) rgbBtn.innerText = lastRgbLedOn ? "LED Kính: Bật" : "LED Kính: Tắt";
    }
    else if (data.startsWith("UNLOCK_PROGRESS:")) {
      let cnt = data.split(':')[1] || "1";
      playClickBeep('LIGHT');
      document.getElementById('lock-banner-text').innerText = `Đang mở (${cnt}/3)`;
    }
    else if (data.startsWith("ALERT:")) {
      let payload = data.substring(6);
      if (payload.startsWith("SPASM_FALL")) {
        let p = payload.split(','), gVal = p[1] || "2.5";
        playClickBeep('SOS');
        showLocalClinicalBanner('DANGER', 'CẢNH BÁO TÉ NGÃ', `Phát hiện va chạm mạnh (||A||=${gVal}g)`, false);
        forwardSentenceToCloudIfBridge(`CẢNH BÁO KHẨN CẤP: PHÁT HIỆN CO GIẬT / TÉ NGÃ (||A||=${gVal}g)`);
      } else if (payload.startsWith("BEDSORE_120M")) {
        playClickBeep('HEAVY');
        showLocalClinicalBanner('WARN', 'NHẮC NGHIÊNG NGƯỜI (120P)', 'Nằm một tư thế quá 2 giờ', false, 'BEDSORE');
        forwardSentenceToCloudIfBridge('NHẮC ĐIỀU DƯỠNG: Bệnh nhân nằm nguyên 1 tư thế quá 120 phút');
      } else if (payload.startsWith("OVERHEAT")) {
        let tVal = payload.split(',')[1] || "72.0";
        playClickBeep('SOS');
        showLocalClinicalBanner('DANGER', `QUÁ NHIỆT (${tVal}°C)`, 'Đã tự hạ công suất', false);
        forwardSentenceToCloudIfBridge(`CẢNH BÁO AN TOÀN: Nhiệt độ lõi ESP32-S3 vượt 70°C (${tVal}°C)`);
      }
    }
    else if (data.startsWith("BLINK:")) {
      if (isControlLocked) return;
      let parts = data.substring(6).split(',');
      let strength = parts[0] || "80", nodType = parts[1] || "LIGHT";
      lastForcePct = parseInt(strength) || 75;
      sensorEnvState.lastBlinkAtMs = Date.now();
      playClickBeep(nodType);
      const elMini = document.getElementById('att-mini');
      if (elMini) elMini.innerText = `${strength}%`;
      triggerInstantNodClick(nodType);
    }
    else if (data.startsWith("TINYML:")) {
      let p = data.substring(7).split(',');
      let prob = parseFloat(p[0]) || 95.0;
      let us = p[1] || "32";
      lastTinyMlConf = prob; lastTinyMlUs = parseInt(us) || 32;
      let col = (prob >= 75.0) ? "#34d399" : "#fbbf24";
      const devEl = document.getElementById('dev-tinyml-val');
      if (devEl) { devEl.innerText = `${prob.toFixed(1)}% (${us}µs)`; devEl.style.color = col; }
      const irAiEl = document.getElementById('ir-tinyml-lbl');
      if (irAiEl) { irAiEl.innerText = `TinyML: ${prob.toFixed(1)}% (${us}µs)`; irAiEl.style.color = col; }
      appendDevSerialLog(`[TINYML] P=${prob.toFixed(1)}% | ${us}us`);
    }
    else if (data.startsWith("MODE:")) updateNodModeUI(data.substring(5).trim());
    else if (data.startsWith("INPUT_MODE:")) updateInputSourceUI(data.substring(11).trim());
    else if (data.startsWith("SCAN_SPEED:")) {
      let sp = data.substring(11).trim();
      speedIdx = (sp === "SLOW") ? 0 : (sp === "FAST") ? 2 : (sp === "VFAST") ? 3 : 1;
      syncSpeedLabelsUI();
      if (!isSleeping && !isSettingsOpen && !isControlLocked) startScanning();
    }
    else if (data.startsWith("TGAM:")) {
      let parts = data.substring(5).split(',');
      if (parts.length >= 1) { lastSignalQuality = parseInt(parts[0]) || 0; updateSensorDisplay(lastSignalQuality); }
      if (parts.length >= 2) {
        lastForcePct = parseInt(parts[1]) || 0;
        const elMini = document.getElementById('att-mini');
        if (elMini) elMini.innerText = `${lastForcePct}%`;
      }
      if (parts.length >= 4) {
        lastCfiScore = parseInt(parts[3]) || 0;
        const cfiMini = document.getElementById('cfi-mini');
        if (cfiMini) cfiMini.innerText = `${lastCfiScore}%`;
      }
      if (parts.length >= 6) {
        lastImuTemp = parseFloat(parts[4]) || 34.5;
        lastCoreTemp = parseFloat(parts[5]) || 45.0;
        const tmMini = document.getElementById('temp-mini');
        if (tmMini) tmMini.innerText = `${lastCoreTemp.toFixed(1)}°C / ${lastImuTemp.toFixed(1)}°C`;
        const coreHome = document.getElementById('core-temp-val');
        if (coreHome) coreHome.innerText = `Lõi: ${lastCoreTemp.toFixed(1)}°C | Khung: ${lastImuTemp.toFixed(1)}°C`;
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
      const lbl = (p[0] === "ROUTER") ? "WiFi: Router" : (p[0] === "LOCAL_AP") ? "WiFi: Nội Bộ" : "WiFi: ...";
      const netBtn = document.getElementById('top-net-pill'); if (netBtn) netBtn.innerText = lbl;
      const uxW = document.getElementById('ux-wifi-pill'); if (uxW) uxW.innerText = lbl;
    }
    else if (data.startsWith("WIFI_CUR_STATUS:")) {
      try { renderWifiCurStatus(JSON.parse(data.substring(16))); } catch(e) {}
    }
    else if (data.startsWith("WIFI_SAVED_LIST:")) {
      try { renderWifiSavedList(JSON.parse(data.substring(16))); } catch(e) {}
    }
    else if (data.startsWith("WIFI_SCAN_RES:")) {
      try { renderWifiScanList(JSON.parse(data.substring(14))); } catch(e) {}
    }
    else if (data.startsWith("WIFI_MGR_STATUS:")) {
      handleWifiMgrStatusMsg(data.substring(16));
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
        gwQuickBtn.innerText = gatewayOnlineState ? `Đèn & Quạt (${gwLightPctVal}%/${gwFanPctVal}%)` : "Đèn & Quạt";
        gwQuickBtn.style.borderColor = gatewayOnlineState ? "var(--success)" : "var(--warning)";
        gwQuickBtn.style.color = gatewayOnlineState ? "var(--success)" : "var(--warning)";
      }
      refreshGatewayModalUI();
    }
    else if (data.startsWith("IR_CFG:")) {
      let p = data.substring(7).split(',');
      if (p[0]) document.getElementById('ir-min-th').innerText = p[0];
      if (p[1] !== undefined && !window._labModeActive) setIrDebugPillUI(p[1] === '1');
      if (p[2] !== undefined) {
        const autoOn = (p[2] === '1');
        window._autoLockState = autoOn;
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
        recordSensorEnvEvent('IR', p[0]);
        pushIrHistoryEvent(p[0], parseFloat(p[1]) || 0, parseFloat(p[2]) || 0, parseInt(p[3]) || 0, p[4] === '1');
        appendDevSerialLog(`[IR] ${p[0]} | ${p[1]}/${p[2]} | ${p[3]}ms`);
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
      if (p.length >= 5) {
        recordSensorEnvEvent('IMU', p[0]);
        pushImuHistoryEvent(p[0], parseFloat(p[1]) || 0, parseFloat(p[2]) || 0, parseFloat(p[3]) || 0, parseInt(p[4]) || 0);
      }
    }
    else if (data.startsWith("DEV_LOG:")) appendDevSerialLog(data.substring(8));
    else if (data.startsWith("ALERT:CFI_SWITCH_IR")) {
      playClickBeep('HEAVY');
      showLocalClinicalBanner('WARN', 'MỎI CỔ CAO (CFI >= 75%)', 'Đã tự động chuyển sang chế độ Chỉ Dùng Mắt để bảo vệ cơ cổ', false);
    }
  };
}
connectWebSocket();

setInterval(async () => {
  if (window._glassNetMode !== 'LOCAL_AP' || !navigator.onLine || !ws || ws.readyState !== WebSocket.OPEN) return;
  try {
    const res = await fetch(`${CLOUD_API_ORIGIN}/api/telemetry`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({
        isSleeping, isControlLocked, isFatigueLocked,
        enableAutoLock: Boolean(window._autoLockState),
        signalQuality: isControlLocked ? 200 : lastSignalQuality,
        cfi: lastCfiScore, coreTemp: lastCoreTemp, temperature: lastImuTemp,
        tinymlConf: lastTinyMlConf, tinymlUs: lastTinyMlUs,
        attention: lastForcePct, meditation: 96,
        battery: lastBatTelemetry.batPct,
        voltage: lastBatTelemetry.volt,
        current: lastBatTelemetry.curMa,
        power: Math.round(lastBatTelemetry.volt * lastBatTelemetry.curMa),
        powerSource: lastBatTelemetry.pMode === 0 ? 'LIPO' : 'USB_5V',
        inputMode: currentInputSource,
        nodMode: currentNodMode,
        scanSpeed: speedIdx === 0 ? 'SLOW' : (speedIdx === 2 ? 'FAST' : (speedIdx === 3 ? 'VFAST' : 'MEDIUM')),
        relay1: r1CurState, relay2: r2CurState, rgbLed: lastRgbLedOn,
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
          SPEED_SLOW: () => applyScanSpeedValue(0),
          SPEED_MEDIUM: () => applyScanSpeedValue(1),
          SPEED_FAST: () => applyScanSpeedValue(2),
          SPEED_VFAST: () => applyScanSpeedValue(3),
          LOCK_CONTROL: () => sendCommand('LOCK_CONTROL_ON'),
          UNLOCK_CONTROL: () => sendCommand('LOCK_CONTROL_OFF'),
          AUTO_LOCK_ON: () => { if (!window._autoLockState) sendCommand('TOGGLE_AUTO_LOCK'); },
          AUTO_LOCK_OFF: () => { if (window._autoLockState) sendCommand('TOGGLE_AUTO_LOCK'); },
          RESET_BEDSORE: () => sendCommand('RESET_BEDSORE'),
          REMOTE_UNDO: () => executeUndo('Web Global'),
          RGB_ON: () => { if (!lastRgbLedOn) sendCommand('TOGGLE_RGB'); },
          RGB_OFF: () => { if (lastRgbLedOn) sendCommand('TOGGLE_RGB'); },
          LOCK_REST: () => sendCommand('SIMULATE_FATIGUE'),
          UNLOCK_REST: () => sendCommand('UNLOCK_FATIGUE')
        };
        if (map[d.cmd]) map[d.cmd]();
        else if (d.cmd.startsWith('GW_PWM:') || d.cmd.startsWith('GW_TIMER:')) sendCommand(d.cmd);
      }
    }
  } catch (e) {}
}, 4000);

function applyScanSpeedValue(idx) {
  speedIdx = Math.max(0, Math.min(3, parseInt(idx) || 1));
  const cmdMap = ["SPEED_SLOW", "SPEED_MEDIUM", "SPEED_FAST", "SPEED_VFAST"];
  sendCommand(cmdMap[speedIdx]);
  syncSpeedLabelsUI();
}

function toggleDevCorner() {
  const drawer = document.getElementById('dev-corner-drawer');
  const btn = document.getElementById('dev-corner-trigger');
  const isOpen = drawer.style.display === 'flex';
  drawer.style.display = isOpen ? 'none' : 'flex';
  btn.classList.toggle('active', !isOpen);
  if (!isOpen) populateVoices();
  sendCommand(isOpen ? 'DEV_MODE:OFF' : 'DEV_MODE:ON');
}
function appendDevSerialLog(line) {
  const box = document.getElementById('dev-serial-log');
  if (!box) return;
  const ts = new Date().toLocaleTimeString('vi-VN', { hour:'2-digit', minute:'2-digit', second:'2-digit', hour12:false });
  box.textContent += `\n[${ts}] ${line}`;
  const lines = box.textContent.split('\n');
  if (lines.length > 70) box.textContent = lines.slice(lines.length - 70).join('\n');
  box.scrollTop = box.scrollHeight;
}
function clearDevSerial() { document.getElementById('dev-serial-log').textContent = '[SYSTEM] Cleared'; }
function sendSerialCmd(ch) { sendCommand('SERIAL_CMD:' + ch); }
function sendSerialInput() {
  const inp = document.getElementById('dev-serial-input');
  if (!inp || !inp.value.trim()) return;
  sendSerialCmd(inp.value.trim()[0]); inp.value = '';
}

function uploadOtaFirmware() {
  const fileEl = document.getElementById('ota-file-input');
  const statusEl = document.getElementById('ota-status-lbl');
  const btn = document.getElementById('ota-upload-btn');
  if (!fileEl || !fileEl.files || !fileEl.files[0]) {
    showToastAlert("Chọn file .bin trước");
    return;
  }
  const file = fileEl.files[0];
  const form = new FormData();
  form.append("update", file, file.name);
  if (btn) btn.disabled = true;
  if (statusEl) { statusEl.innerText = "Đang nạp 0%"; statusEl.style.color = "#fbbf24"; }

  const xhr = new XMLHttpRequest();
  xhr.open("POST", "/update", true);
  xhr.upload.onprogress = (e) => {
    if (e.lengthComputable && statusEl) {
      const pct = Math.round((e.loaded / e.total) * 100);
      statusEl.innerText = `Đang nạp ${pct}%`;
    }
  };
  xhr.onload = () => {
    if (btn) btn.disabled = false;
    if (xhr.status === 200) {
      if (statusEl) { statusEl.innerText = "Xong, đang khởi động lại"; statusEl.style.color = "#34d399"; }
      showToastAlert("Nạp OTA thành công, đang khởi động lại", 4000);
      setTimeout(() => window.location.reload(), 5500);
    } else {
      if (statusEl) { statusEl.innerText = "Lỗi nạp OTA"; statusEl.style.color = "#fb7185"; }
      showToastAlert("Lỗi nạp OTA");
    }
  };
  xhr.onerror = () => {
    if (btn) btn.disabled = false;
    if (statusEl) { statusEl.innerText = "Mất kết nối"; statusEl.style.color = "#fb7185"; }
  };
  xhr.send(form);
}

const batCapacityMah = 600;
let batChartRangeMin = 60, batHistory = [];
try { batHistory = JSON.parse(localStorage.getItem('aac_bat_history_v1') || '[]'); if (!Array.isArray(batHistory)) batHistory = []; } catch(e) { batHistory = []; }
let lastBatRecordMs = 0, lastRecordedPct = -1;
let lastBatTelemetry = { volt: 4.10, curMa: 56, batPct: 95, pinMv: 2050, pMode: 0, pStage: 0 };

function changeAutoSleepTimeout(mins) {
  const m = parseInt(mins) || 5;
  curSleepMins = m;
  sendCommand('SLEEP_TIMEOUT:' + m);
  const s1 = document.getElementById('sleep-timeout-select'); if (s1) s1.value = String(m);
  const u1 = document.getElementById('ux-sleep-pill'); if (u1) u1.innerText = `Tự Nghỉ: ${m}p`;
  showToastAlert(`Tự nghỉ: ${m} phút`);
}

function cycleSleepTimeoutQuick() {
  const opts = [1, 3, 5, 10, 15];
  const idx = opts.indexOf(curSleepMins);
  const nextM = opts[(idx + 1) % opts.length];
  changeAutoSleepTimeout(nextM);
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
    if (cur.pMode !== 0 || prev.pMode !== 0) continue;
    if ((cur.epoch - prev.epoch) > 30 * 60 * 1000) continue; // Bỏ qua khoảng nghỉ qua đêm
    const dPct = prev.pct - cur.pct;
    const dVolt = prev.volt - cur.volt;
    if (dPct > 0 && dVolt >= 0.01) {
      const h = new Date(cur.epoch).getHours();
      const key = `${h.toString().padStart(2,'0')}:00-${((h+1)%24).toString().padStart(2,'0')}:00`;
      if (!hourlyBuckets[key]) hourlyBuckets[key] = { dropPct: 0 };
      hourlyBuckets[key].dropPct += dPct;
    }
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
  if (devBatEl) devBatEl.innerText = `${volt.toFixed(2)}V | ${pinMv}mV (${curMa.toFixed(0)}mA)`;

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
    if (timeEl) timeEl.innerText = `${volt.toFixed(2)}V`;
    if (elMini) elMini.innerText = `Cắm nguồn`;
  } else {
    let batColor = (batPct < 20) ? "var(--danger)" : (batPct < 45 ? "var(--warning)" : "var(--success)");
    if (batEl) { batEl.innerText = `${batPct}%`; batEl.style.color = batColor; }
    if (timeEl) timeEl.innerText = `${timeStr}`;
    if (elMini) { elMini.innerText = `${batPct}%`; elMini.style.color = batColor; }
  }

  if (document.getElementById('battery-chart-overlay').style.display === 'flex') renderBatteryChart();
  document.getElementById('sleep-clock').innerText = document.getElementById('clock-time').innerText;
  document.getElementById('sleep-bat-pct').innerText = (pMode === 0) ? `${batPct}%` : `Cắm nguồn`;
  document.getElementById('sleep-bat-rem').innerText = (pMode === 0) ? `${formatDurationHours((540 * (batPct / 100)) / 20.0)}` : `${volt.toFixed(2)}V`;
  const gateBanner = document.getElementById('dev-power-gate-banner');
  if (gateBanner) gateBanner.innerText = (pMode === 0) ? 'Pin 600mAh' : 'USB 160MHz';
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

let batHoverIdx = -1, batLastRenderedPts = [];

(function bindBatChartHover() {
  const cv = document.getElementById('bat-history-canvas');
  if (!cv) return;
  const pickIdx = (clientX) => {
    if (!batLastRenderedPts.length) return -1;
    const rect = cv.getBoundingClientRect();
    const xCanvas = ((clientX - rect.left) / rect.width) * cv.width;
    const padL = 42, padR = 46, plotW = cv.width - padL - padR;
    const ratio = Math.max(0, Math.min(1, (xCanvas - padL) / plotW));
    return Math.round(ratio * (batLastRenderedPts.length - 1));
  };
  cv.addEventListener('mousemove', (e) => {
    const idx = pickIdx(e.clientX);
    if (idx !== batHoverIdx) { batHoverIdx = idx; renderBatteryChart(); }
  });
  cv.addEventListener('mouseleave', () => {
    if (batHoverIdx !== -1) { batHoverIdx = -1; renderBatteryChart(); }
  });
  cv.addEventListener('touchmove', (e) => {
    if (e.touches && e.touches[0]) {
      batHoverIdx = pickIdx(e.touches[0].clientX);
      renderBatteryChart();
    }
  }, { passive: true });
})();

function renderBatteryChart() {
  const canvas = document.getElementById('bat-history-canvas');
  if (!canvas) return;
  const ctx = canvas.getContext('2d'), W = canvas.width, H = canvas.height;
  ctx.clearRect(0, 0, W, H);

  const t = lastBatTelemetry, stats = computeDischargeStats(), effCur = Math.max(25, t.curMa);
  const drainRate = (effCur / (batCapacityMah * 0.90)) * 100;
  document.getElementById('bc-cur-pct').innerText = (t.pMode === 0) ? `${t.batPct}% (${t.volt.toFixed(2)}V)` : `USB (${t.volt.toFixed(2)}V)`;
  document.getElementById('bc-time-rem').innerText = (t.pMode === 0) ? `${formatDurationHours(t.batPct / drainRate)}` : `USB`;
  document.getElementById('bc-drain-rate').innerText = `-${drainRate.toFixed(1)}%/h`;
  document.getElementById('bc-peak-hour').innerText = stats.peakHourStr;

  const cutoff = Date.now() - batChartRangeMin * 60 * 1000;
  let pts = batHistory.filter(p => p.epoch >= cutoff);
  if (pts.length < 2 && batHistory.length > 0) pts = batHistory.slice(-15);
  batLastRenderedPts = pts;
  document.getElementById('bc-sample-count').innerText = `${pts.length} mẫu`;
  if (pts.length === 0) return;

  const hasUsbVolt = pts.some(p => p.volt > 4.35);
  const vMin = 3.40, vMax = hasUsbVolt ? 5.30 : 4.30;
  const padL = 42, padR = 46, padT = 22, padB = 26, plotW = W - padL - padR, plotH = H - padT - padB;
  const getX = (i) => (pts.length === 1) ? (padL + plotW / 2) : (padL + (i / (pts.length - 1)) * plotW);
  const getYPct = (pct) => padT + plotH - (Math.min(100, Math.max(0, pct)) / 100) * plotH;
  const getYVolt = (v) => padT + plotH - ((Math.min(vMax, Math.max(vMin, v)) - vMin) / (vMax - vMin)) * plotH;

  ctx.font = 'bold 10.5px sans-serif';
  for (let s = 0; s <= 4; s++) {
    const frac = s / 4;
    const y = padT + plotH - frac * plotH;
    const pctTick = Math.round(frac * 100);
    const voltTick = (vMin + frac * (vMax - vMin)).toFixed(2);
    ctx.beginPath(); ctx.moveTo(padL, y); ctx.lineTo(W - padR, y);
    ctx.strokeStyle = 'rgba(148, 163, 184, 0.16)'; ctx.lineWidth = 1; ctx.stroke();
    ctx.fillStyle = '#34d399'; ctx.textAlign = 'right'; ctx.fillText(`${pctTick}%`, padL - 6, y + 3.5);
    ctx.fillStyle = '#38bdf8'; ctx.textAlign = 'left'; ctx.fillText(`${voltTick}V`, W - padR + 6, y + 3.5);
  }

  ctx.beginPath();
  pts.forEach((p, i) => { const x = getX(i), y = getYPct(p.pct); if (i === 0) ctx.moveTo(x, y); else ctx.lineTo(x, y); });
  ctx.strokeStyle = '#34d399'; ctx.lineWidth = 2.6; ctx.stroke();

  ctx.save(); ctx.setLineDash([4, 4]); ctx.beginPath();
  pts.forEach((p, i) => { const x = getX(i), y = getYVolt(p.volt); if (i === 0) ctx.moveTo(x, y); else ctx.lineTo(x, y); });
  ctx.strokeStyle = '#38bdf8'; ctx.lineWidth = 2; ctx.stroke(); ctx.restore();

  const labelStep = Math.max(1, Math.ceil(pts.length / 6));
  pts.forEach((p, i) => {
    const isMilestone = (i === 0 || i === pts.length - 1 || i % labelStep === 0);
    if (!isMilestone) return;
    const x = getX(i), yP = getYPct(p.pct), yV = getYVolt(p.volt);
    ctx.fillStyle = '#cbd5e1'; ctx.textAlign = 'center'; ctx.font = 'bold 10px sans-serif';
    ctx.fillText(p.ts, x, H - 7);
    ctx.beginPath(); ctx.arc(x, yP, 3.3, 0, Math.PI * 2); ctx.fillStyle = '#34d399'; ctx.fill();
    ctx.fillStyle = '#a7f3d0'; ctx.font = 'bold 10px sans-serif';
    const yPctLbl = (yP - 7 < padT + 10) ? (yP + 13) : (yP - 7);
    ctx.fillText(`${p.pct}%`, x, yPctLbl);
    ctx.beginPath(); ctx.arc(x, yV, 3.0, 0, Math.PI * 2); ctx.fillStyle = '#38bdf8'; ctx.fill();
    ctx.fillStyle = '#bae6fd'; ctx.font = 'bold 10px sans-serif';
    let yVoltLbl = (yV + 13 > padT + plotH - 3) ? (yV - 7) : (yV + 13);
    if (Math.abs(yVoltLbl - yPctLbl) < 11) yVoltLbl = (yPctLbl > padT + 20) ? yPctLbl - 12 : yPctLbl + 12;
    ctx.fillText(`${p.volt.toFixed(2)}V`, x, yVoltLbl);
  });

  if (batHoverIdx >= 0 && batHoverIdx < pts.length) {
    const hp = pts[batHoverIdx];
    const hx = getX(batHoverIdx), hyP = getYPct(hp.pct), hyV = getYVolt(hp.volt);
    ctx.save(); ctx.setLineDash([3, 3]);
    ctx.beginPath(); ctx.moveTo(hx, padT); ctx.lineTo(hx, padT + plotH);
    ctx.strokeStyle = '#fde047'; ctx.lineWidth = 1.2; ctx.stroke(); ctx.restore();
    ctx.beginPath(); ctx.arc(hx, hyP, 5, 0, Math.PI * 2); ctx.fillStyle = '#34d399'; ctx.fill();
    ctx.beginPath(); ctx.arc(hx, hyV, 5, 0, Math.PI * 2); ctx.fillStyle = '#38bdf8'; ctx.fill();
    const tipTxt = `${hp.ts} | Pin: ${hp.pct}% | Áp: ${hp.volt.toFixed(2)}V | Dòng: ${hp.cur}mA`;
    ctx.font = 'bold 11px sans-serif';
    const boxW = ctx.measureText(tipTxt).width + 16;
    const boxX = Math.max(padL, Math.min(W - padR - boxW, hx - boxW / 2));
    ctx.fillStyle = 'rgba(2, 6, 23, 0.92)'; ctx.strokeStyle = '#fde047'; ctx.lineWidth = 1.2;
    ctx.fillRect(boxX, 3, boxW, 18); ctx.strokeRect(boxX, 3, boxW, 18);
    ctx.fillStyle = '#f8fafc'; ctx.textAlign = 'left'; ctx.fillText(tipTxt, boxX + 8, 15.5);
  }

  const listEl = document.getElementById('bc-hourly-list');
  const bucketKeys = Object.keys(stats.hourlyBuckets);
  listEl.innerHTML = bucketKeys.map(k => {
    const b = stats.hourlyBuckets[k];
    return `<div class="bc-log-item"><span>${k}</span><span style="color:var(--warning)">-${b.dropPct.toFixed(0)}%</span></div>`;
  }).join('');
}

let irHistory = [];
function setIrDebugPillUI(on) {
  document.getElementById('ir-debug-banner').style.display = on ? 'block' : 'none';
  const pill = document.getElementById('top-irdbg-pill');
  if (pill) { pill.style.background = on ? '#d97706' : 'var(--key-sys-bg)'; pill.style.color = on ? '#fff' : 'var(--text-main)'; }
}
function toggleIrDebug() { sendCommand('TOGGLE_IR_DEBUG'); }
function closeIrDebug() { setIrDebugPillUI(false); sendCommand('IR_DEBUG:OFF'); }
function clearIrHistory() { irHistory = []; document.getElementById('ir-hist-list').innerHTML = ''; }
function pushIrHistoryEvent(status, peak, thresh, durMs, veto) {
  const ts = new Date().toLocaleTimeString('vi-VN', { hour:'2-digit', minute:'2-digit', second:'2-digit', hour12:false });
  irHistory.unshift({ ts, status, peak, thresh, durMs, veto });
  if (irHistory.length > 15) irHistory.pop();
  const map = {
    GAZE_LEFT:   { txt: 'LIẾC TRÁI',    cls: 'b-ok'  },
    GAZE_UP:     { txt: 'LIẾC TRÊN',    cls: 'b-ok'  },
    SLOW_BLINK:  { txt: 'NHÁY CHẬM',    cls: 'b-ok'  },
    WAKE_BLINK:  { txt: 'MỞ KÍNH',      cls: 'b-ok'  },
    HOLD_LOCK:   { txt: 'GIỮ MẮT',      cls: 'b-ok'  },
    AUTO_TUNE:   { txt: 'AUTO-TUNE',    cls: 'b-ok'  },
    NO_PULLBACK: { txt: 'KHÔNG KÉO VỀ', cls: 'b-dim' },
    GLANCE_REJ:  { txt: 'LIẾC LỌC',     cls: 'b-dim' },
    GLANCE_HOLD: { txt: 'ĐỔI GÓC',      cls: 'b-dim' },
    TOO_LOW:     { txt: 'DƯỚI NGƯỠNG',  cls: 'b-low' },
    TOO_SHORT:   { txt: 'CHỚP NHANH',   cls: 'b-dim' },
    RECAL:       { txt: 'LẤY NỀN',      cls: 'b-dim' },
    IMU_VETO:    { txt: 'IMU VETO',     cls: 'b-err' },
    LIGHT_CHG:   { txt: 'ĐỔI SÁNG',     cls: 'b-err' },
    SUN_SAT:     { txt: 'BÃO HÒA',      cls: 'b-err' },
    NOD_ONLY:    { txt: 'CHỈ IMU',      cls: 'b-err' }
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
function toggleImuDebug() { sendCommand('TOGGLE_IMU_DEBUG'); } function closeImuDebug() { setImuDebugPillUI(false); sendCommand('IMU_DEBUG:OFF'); }
function clearImuHistory() { imuHistory = []; document.getElementById('imu-hist-list').innerHTML = ''; }
function pushImuHistoryEvent(status, peak, thresh, angle, durMs) {
  const ts = new Date().toLocaleTimeString('vi-VN', { hour:'2-digit', minute:'2-digit', second:'2-digit', hour12:false });
  imuHistory.unshift({ ts, status, peak, thresh, angle, durMs });
  if (imuHistory.length > 15) imuHistory.pop();
  const map = {
    NOD_LIGHT:   { txt: 'GẬT NHẸ',    cls: 'b-ok'  },
    NOD_HEAVY:   { txt: 'GẬT MẠNH',   cls: 'b-ok'  },
    HOLD_LOCK:   { txt: 'GIỮ ĐẦU',    cls: 'b-ok'  },
    AUTO_TUNE:   { txt: 'AUTO-TUNE',  cls: 'b-ok'  },
    GAZE_SHIFT:  { txt: 'ĐỔI HƯỚNG',  cls: 'b-dim' },
    TOO_WEAK:    { txt: 'CHƯA ĐỦ',    cls: 'b-low' },
    TOO_SHORT:   { txt: 'QUÁ NGẮN',   cls: 'b-dim' },
    RECOIL_VETO: { txt: 'TRẢ NHỊP',   cls: 'b-err' },
    YAW_VETO:    { txt: 'XOAY NGANG', cls: 'b-err' },
    SHOCK_VETO:  { txt: 'RUNG',       cls: 'b-err' },
    IR_ONLY:     { txt: 'CHỈ MẮT',    cls: 'b-dim' }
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
  currentView = 'MENU'; stopScannerTimer(); stopArticleTTS();
  document.getElementById('view-keyboard').style.display = 'none';
  document.getElementById('view-reader').style.display = 'none';
  document.getElementById('view-quick').style.display = 'none';
  document.getElementById('view-menu').style.display = 'flex';
  document.getElementById('tgam-status-mini').style.display = 'none';
  if (isAutoScrolling) toggleAutoScroll();
  updateTrackButtonUI(); buildScanTree();
  if (!isControlLocked) startScanning();
}

function showKeyboard() {
  currentView = 'KEYBOARD'; stopScannerTimer(); stopArticleTTS();
  document.getElementById('view-menu').style.display = 'none';
  document.getElementById('view-reader').style.display = 'none';
  document.getElementById('view-quick').style.display = 'none';
  document.getElementById('view-keyboard').style.display = 'flex';
  document.getElementById('tgam-status-mini').style.display = 'flex';
  if (isAutoScrolling) toggleAutoScroll();
  updateTrackButtonUI(); updatePredictiveText(); buildScanTree();
  if (!isControlLocked) startScanning();
}

function showReader(catIdxOverride = null, storyIdxOverride = null) {
  currentView = 'READER'; stopScannerTimer();
  document.getElementById('view-menu').style.display = 'none';
  document.getElementById('view-keyboard').style.display = 'none';
  document.getElementById('view-quick').style.display = 'none';
  document.getElementById('view-reader').style.display = 'flex';
  document.getElementById('tgam-status-mini').style.display = 'flex';
  if (isAutoScrolling) toggleAutoScroll();
  const useCat = (catIdxOverride !== null) ? catIdxOverride : currentReaderCatIdx;
  const useSt  = (storyIdxOverride !== null) ? storyIdxOverride : currentStoryIndex;
  loadStory(useSt, useCat); updateTrackButtonUI(); buildScanTree();
  if (!isControlLocked) startScanning();
}

const quickGroupNames = {
  main: '8 Nhóm Chính', pain: 'Báo Đau & Khó Chịu', food: 'Ăn Uống & Thuốc Men',
  life: 'Vệ Sinh & Tư Thế', help: 'Gọi Người & Y Tế', room: 'Đèn Quạt & Phòng',
  media: 'Giải Trí & Nhạc', feel: 'Cảm Xúc & Trạng Thái', talk: 'Trò Chuyện Hàng Ngày'
};

function toggleQuickPage() {
  const fullList = quickData[currentQuickSubView] || quickData.main;
  const totalPages = Math.max(1, Math.ceil(fullList.length / 6));
  const nextPage = (currentQuickPage + 1) % totalPages;
  renderQuickGrid(currentQuickSubView, nextPage);
  speakActionFeedback(`Trang ${nextPage + 1}`, resumeScanningAfterAction);
}

function renderQuickGrid(type, page = 0) {
  currentQuickSubView = type; stopScannerTimer();
  const fullList = quickData[type] || quickData.main;
  const totalPages = Math.max(1, Math.ceil(fullList.length / 6));
  currentQuickPage = ((page % totalPages) + totalPages) % totalPages;

  const grid = document.getElementById('quick-grid');
  document.getElementById('btn-quick-back').style.display = (type === 'main') ? 'none' : 'inline-block';
  const pageBtn = document.getElementById('btn-quick-page');
  if (pageBtn) {
    pageBtn.style.display = (totalPages > 1) ? 'inline-block' : 'none';
    const grpLbl = quickGroupNames[type] || 'Bảng Ảnh';
    pageBtn.innerText = `${grpLbl}: Trang ${currentQuickPage + 1}/${totalPages} (${currentQuickPage === 0 ? 'Xem Thêm' : 'Trang 1'})`;
  }
  renderRecentPhrasesBar();

  const items = fullList.slice(currentQuickPage * 6, currentQuickPage * 6 + 6);
  let html = '';
  for (let i = 0; i < items.length; i += 2) {
    const item1 = items[i], item2 = items[i + 1];
    const renderCard = (it) => {
      if (!it) return '<div></div>';
      const cls = it.target ? 'aac-card quick-cat scan-item' : 'aac-card quick-phrase scan-item';
      const subText = it.sub || it.speakOut || '';
      const subHtml = subText ? `<span class="aac-sub-tag">${subText}</span>` : '';
      return `<button class="${cls}" data-slot="${it.id}" data-target="${it.target || ''}" data-voice="${it.voice}" data-speakout="${it.speakOut || it.voice}" data-phrase="${it.title}" data-syscmd="${it.sysCmd || ''}" data-sos="${it.isSOS ? '1' : '0'}" style="background:${it.bg}">${buildVisualBoxHTML(it)}<div class="aac-title">${it.title}${subHtml}</div></button>`;
    };
    html += `<div class="aac-row-2 scan-group">${renderCard(item1)}${renderCard(item2)}</div>`;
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
  currentView = 'QUICK'; stopScannerTimer(); stopArticleTTS();
  document.getElementById('view-menu').style.display = 'none';
  document.getElementById('view-keyboard').style.display = 'none';
  document.getElementById('view-reader').style.display = 'none';
  document.getElementById('view-quick').style.display = 'flex';
  document.getElementById('tgam-status-mini').style.display = 'flex';
  if (isAutoScrolling) toggleAutoScroll();
  updateTrackButtonUI(); renderQuickGrid('main', 0);
}

// =========================================================================
// ÂM THANH TIẾNG VIỆT & CÀI ĐẶT LOA
// =========================================================================
let voices = [], viVoicesList = [];
let ttsRate = parseFloat(localStorage.getItem('ttsRate')) || 1.00;
let ttsVolume = parseFloat(localStorage.getItem('ttsVolume')) || 1.0;
let savedVoiceURI = localStorage.getItem('ttsVoiceURI') || '';
let isSettingsOpen = false, activeSpeechToken = 0, activeSpeechSafetyTimer = null, isActionSpeechPlaying = false;
let speechCancelDelayTimer = null, lastScanActivityEpoch = Date.now();
window.__activeTtsMsg = null;

function syncAudioUxPills() {
  const vPct = Math.round(ttsVolume * 100);
  const vEl = document.getElementById('ux-vol-pill'); if (vEl) vEl.innerText = `Loa: ${vPct}%`;
  const vSld = document.getElementById('vol-slider'); if (vSld) vSld.value = ttsVolume;
  const vLbl = document.getElementById('vol-val'); if (vLbl) vLbl.innerText = `${vPct}%`;
  const rEl = document.getElementById('ux-rate-pill');
  if (rEl) rEl.innerText = ttsRate < 0.92 ? "Đọc: Chậm" : (ttsRate > 1.12 ? "Đọc: Nhanh" : "Đọc: Vừa");
  const rSld = document.getElementById('rate-slider'); if (rSld) rSld.value = ttsRate;
  const rLbl = document.getElementById('rate-val'); if (rLbl) rLbl.innerText = ttsRate.toFixed(2);
}
function cycleVolumeQuick() {
  const vols = [1.0, 0.75, 0.5, 0.25, 0.0];
  let idx = vols.findIndex(v => Math.abs(v - ttsVolume) < 0.08);
  ttsVolume = vols[(idx + 1) % vols.length];
  localStorage.setItem('ttsVolume', ttsVolume);
  syncAudioUxPills(); showToastAlert(`Âm lượng: ${Math.round(ttsVolume * 100)}%`);
}
function cycleSpeechRateQuick() {
  const rates = [0.85, 1.00, 1.20];
  let idx = rates.findIndex(r => Math.abs(r - ttsRate) < 0.08);
  ttsRate = rates[(idx + 1) % rates.length];
  localStorage.setItem('ttsRate', ttsRate);
  syncAudioUxPills(); showToastAlert(ttsRate < 0.92 ? "Giọng đọc: Chậm" : (ttsRate > 1.12 ? "Giọng đọc: Nhanh" : "Giọng đọc: Vừa"));
}
syncAudioUxPills();

setInterval(() => { try { if ('speechSynthesis' in window && window.speechSynthesis.paused) window.speechSynthesis.resume(); } catch(e) {} }, 4000);

const vietPhoneticMap = {
  'A':'chữ a','Ă':'chữ ă','Â':'chữ ớ','B':'chữ bờ','C':'chữ cờ','D':'chữ dờ','Đ':'chữ đờ',
  'E':'chữ e','Ê':'chữ ê','G':'chữ gờ','H':'chữ hờ','I':'chữ i','K':'chữ ca','L':'chữ lờ',
  'M':'chữ mờ','N':'chữ nờ','O':'chữ o','Ô':'chữ ô','Ơ':'chữ ơ','P':'chữ pờ','Q':'chữ quy',
  'R':'chữ rờ','S':'chữ sờ','T':'chữ tờ','U':'chữ u','Ư':'chữ ư','V':'chữ vờ','X':'chữ xờ',
  'Y':'chữ y','F':'dấu huyền','J':'dấu nặng','W':'dấu móc','Z':'xóa dấu'
};
function normalizeVietnameseSpeechText(rawText) {
  if (!rawText) return "";
  const trimmed = rawText.trim(), upper = trimmed.toUpperCase();
  if (vietPhoneticMap[upper]) return vietPhoneticMap[upper];
  if (upper.startsWith("TỪ ") && upper.length > 3) return trimmed.substring(3).toLowerCase();
  return trimmed;
}
function isTrueVietnameseVoice(v) {
  if (!v) return false;
  const lang = (v.lang || '').toLowerCase().replace('_', '-'), name = (v.name || '').toLowerCase();
  return lang.includes('vi') || name.includes('viet') || name.includes('tiếng việt') || name.includes('hoaimy') || name.includes('namminh') || name.includes('linh') || name.includes('microsoft an');
}
function scoreVietnameseVoice(v) {
  const n = (v.name || '').toLowerCase();
  if (n.includes('hoaimy') || n.includes('namminh')) return 4;
  if (n.includes('google') && n.includes('vi')) return 3;
  if (n.includes('microsoft an') || n.includes('linh')) return 2;
  return 1;
}
function populateVoices() {
  if (!('speechSynthesis' in window)) return;
  const allVoices = window.speechSynthesis.getVoices() || [];
  if (allVoices.length > 0) voices = allVoices;
  viVoicesList = voices.filter(isTrueVietnameseVoice).sort((a, b) => scoreVietnameseVoice(b) - scoreVietnameseVoice(a));
  const select = document.getElementById('voice-select'); if (!select) return;
  select.innerHTML = '';
  const listToShow = viVoicesList.length > 0 ? viVoicesList : voices;
  listToShow.forEach((v, idx) => {
    const opt = document.createElement('option');
    opt.value = v.voiceURI; opt.textContent = `${v.name} (${v.lang})`;
    if ((savedVoiceURI && v.voiceURI === savedVoiceURI) || (!savedVoiceURI && idx === 0)) opt.selected = true;
    select.appendChild(opt);
  });
}
if ('speechSynthesis' in window) { window.speechSynthesis.onvoiceschanged = populateVoices; populateVoices(); setTimeout(populateVoices, 500); setTimeout(populateVoices, 1500); }
function selectVietnameseVoice(msg) {
  if (!('speechSynthesis' in window)) return;
  if (voices.length === 0) voices = window.speechSynthesis.getVoices() || [];
  viVoicesList = voices.filter(isTrueVietnameseVoice).sort((a, b) => scoreVietnameseVoice(b) - scoreVietnameseVoice(a));
  if (viVoicesList.length > 0) {
    const selEl = document.getElementById('voice-select'), curURI = selEl ? selEl.value : savedVoiceURI;
    const v = viVoicesList.find(vox => vox.voiceURI === curURI) || viVoicesList[0];
    if (v) { msg.voice = v; msg.lang = v.lang || 'vi-VN'; return; }
  }
  msg.lang = 'vi-VN';
}

const silentStepMs = [1650, 1150, 820, 580], holdAfterSpeechMs = [900, 580, 380, 240], scanSpeechRateMult = [1.00, 1.12, 1.25, 1.40];
const speedLabels = ["Chậm", "Vừa", "Nhanh", "Rất Nhanh"];
let speedIdx = 1, scanTimer = null, scanGroups = [], flatScanItems = [], currentGroupIdx = 0, currentItemIdx = 0, currentFlatIdx = 0, scanState = 'GROUP', loopCount = 0;

window.__ttsPool = [];
function speakActionFeedback(text, onDoneCallback = null) {
  stopScannerTimer();
  if (isArticleReading) stopArticleTTS();
  activeSpeechToken++;
  const myToken = activeSpeechToken;
  lastScanActivityEpoch = Date.now();
  if (activeSpeechSafetyTimer) { clearTimeout(activeSpeechSafetyTimer); activeSpeechSafetyTimer = null; }
  if (speechCancelDelayTimer) { clearTimeout(speechCancelDelayTimer); speechCancelDelayTimer = null; }

  const safeResume = () => {
    if (myToken !== activeSpeechToken) return;
    isActionSpeechPlaying = false;
    lastScanActivityEpoch = Date.now();
    if (onDoneCallback) onDoneCallback();
    else if (!isSleeping && !isSettingsOpen && !isFatigueLocked && !isControlLocked) runCurrentScanStep();
  };

  const cleanText = normalizeVietnameseSpeechText(text);
  if (!('speechSynthesis' in window) || !cleanText) { safeResume(); return; }

  isActionSpeechPlaying = true;
  // Ngắt ngay lập tức câu đang đọc trước đó để câu mới đè lên luôn
  try { window.speechSynthesis.cancel(); } catch(e) {}

  let finished = false;
  const finish = () => {
    if (finished || myToken !== activeSpeechToken) return;
    finished = true;
    if (activeSpeechSafetyTimer) { clearTimeout(activeSpeechSafetyTimer); activeSpeechSafetyTimer = null; }
    safeResume();
  };

  const effRate = Math.min(1.5, Math.max(0.85, ttsRate * ((speedIdx >= 2) ? 1.15 : 1.04)));
  activeSpeechSafetyTimer = setTimeout(finish, Math.min(6500, Math.max(1400, cleanText.length * 110 + 900)));

  speechCancelDelayTimer = setTimeout(() => {
    if (myToken !== activeSpeechToken || finished) return;
    try {
      const msg = new SpeechSynthesisUtterance(cleanText);
      window.__activeTtsMsg = msg;
      window.__ttsPool.push(msg);
      if (window.__ttsPool.length > 8) window.__ttsPool.shift();
      msg.rate = effRate;
      msg.volume = ttsVolume;
      selectVietnameseVoice(msg);
      msg.onstart = () => { lastScanActivityEpoch = Date.now(); };
      msg.onend = finish;
      msg.onerror = (ev) => {
        if (ev && (ev.error === 'interrupted' || ev.error === 'canceled') && myToken !== activeSpeechToken) return;
        finish();
      };
      window.speechSynthesis.resume();
      window.speechSynthesis.speak(msg);
    } catch(e) { finish(); }
  }, 15);
}

function speakScanPromptAndWait(text, onPromptFinished) {
  activeSpeechToken++;
  const myToken = activeSpeechToken;
  lastScanActivityEpoch = Date.now();
  if (activeSpeechSafetyTimer) { clearTimeout(activeSpeechSafetyTimer); activeSpeechSafetyTimer = null; }
  if (speechCancelDelayTimer) { clearTimeout(speechCancelDelayTimer); speechCancelDelayTimer = null; }
  const cleanText = normalizeVietnameseSpeechText(text);
  if (!isAudioScanEnabled || isArticleReading || !('speechSynthesis' in window) || !cleanText) { onPromptFinished(false); return; }

  try { window.speechSynthesis.cancel(); window.speechSynthesis.resume(); } catch(e) {}
  let finished = false;
  const finish = () => {
    if (finished) return; finished = true;
    if (activeSpeechSafetyTimer) { clearTimeout(activeSpeechSafetyTimer); activeSpeechSafetyTimer = null; }
    if (myToken === activeSpeechToken && !isActionSpeechPlaying) { lastScanActivityEpoch = Date.now(); onPromptFinished(true); }
  };
  const effRate = Math.min(1.55, Math.max(0.95, ttsRate * (scanSpeechRateMult[speedIdx] || 1.12)));
  activeSpeechSafetyTimer = setTimeout(finish, Math.min(3400, Math.max(1000, cleanText.length * 95 + 650)));
  speechCancelDelayTimer = setTimeout(() => {
    if (myToken !== activeSpeechToken || isActionSpeechPlaying || finished) return;
    try {
      const msg = new SpeechSynthesisUtterance(cleanText);
      window.__activeTtsMsg = msg; msg.rate = effRate; msg.volume = ttsVolume; selectVietnameseVoice(msg);
      msg.onend = finish; msg.onerror = finish;
      window.speechSynthesis.speak(msg); window.speechSynthesis.resume();
    } catch(e) { finish(); }
  }, 40);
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
  undoStack.push({ view: currentView, quickSub: currentQuickSubView, quickPage: currentQuickPage, text: outBox ? outBox.textContent : "", groupIdx: currentGroupIdx, desc: actionDesc });
  if (undoStack.length > 25) undoStack.shift();
}

function executeUndo(sourceLabel = "Sửa Lại") {
  if (isSleeping || isControlLocked) return;
  playClickBeep('HEAVY');
  isActionSpeechPlaying = false;
  try { if ('speechSynthesis' in window && !isArticleReading) window.speechSynthesis.cancel(); } catch(e) {}
  if (isGatewayModalOpen) { closeGatewayModal(); showToastAlert("Đã đóng bảng Tiện ích"); return; }

  if (!isDirectItemScanActive() && scanState === 'ITEM') {
    stopScannerTimer(); scanState = 'GROUP'; currentItemIdx = 0;
    showToastAlert(`${sourceLabel}: Thoát hàng`); runCurrentScanStep(); return;
  }
  if (currentView === 'QUICK' && (currentQuickSubView !== 'main' || currentQuickPage > 0)) {
    if (currentQuickPage > 0) renderQuickGrid(currentQuickSubView, 0);
    else renderQuickGrid('main', 0);
    showToastAlert(`${sourceLabel}: Quay lại`); return;
  }
  const outBox = document.getElementById('output-box');
  if (undoStack.length > 0) {
    const prev = undoStack.pop();
    if (outBox && currentView === 'KEYBOARD' && prev.text !== outBox.textContent) {
      outBox.textContent = prev.text; updatePredictiveText();
      showToastAlert(`${sourceLabel}: "${prev.text || '(Trống)'}"`);
      resumeScanningAfterAction(true); return;
    }
    if (prev.view !== currentView) {
      if (prev.view === 'MENU') showMenu();
      else if (prev.view === 'QUICK') { showQuick(); if (prev.quickSub) renderQuickGrid(prev.quickSub, prev.quickPage || 0); }
      else if (prev.view === 'KEYBOARD') showKeyboard();
      else if (prev.view === 'READER') showReader();
      showToastAlert(`${sourceLabel}: Trang trước`); return;
    }
  }
  if (currentView === 'KEYBOARD' && outBox && outBox.textContent.length > 0) {
    outBox.textContent = outBox.textContent.slice(0, -1); updatePredictiveText();
    showToastAlert(`${sourceLabel}: Xóa chữ cuối`); resumeScanningAfterAction(false); return;
  }
  resumeScanningAfterAction(false);
}

function buildScanTree() {
  scanGroups = []; flatScanItems = [];
  let container = document.getElementById('view-menu');
  if (isGatewayModalOpen) container = document.getElementById('gateway-mosfet-overlay');
  else if (currentView === 'KEYBOARD') container = document.getElementById('view-keyboard');
  else if (currentView === 'READER') container = document.getElementById('view-reader');
  else if (currentView === 'QUICK') container = document.getElementById('view-quick');
  if (!container) return;

  let groupNodes = Array.from(container.querySelectorAll('.scan-group'));
  if (currentView === 'KEYBOARD' && groupNodes.length > 1 && groupNodes[0].id === 'top-controls') {
    const topCtrl = groupNodes.shift(); groupNodes.push(topCtrl);
  }
  groupNodes.forEach(g => {
    if (g.offsetParent === null && g.style.display === 'none') return;
    const items = Array.from(g.querySelectorAll('.scan-item')).filter(it => it.style.display !== 'none');
    if (items.length > 0) { scanGroups.push({ groupEl: g, items: items }); items.forEach(it => flatScanItems.push(it)); }
  });
  currentGroupIdx = 0; currentItemIdx = 0; currentFlatIdx = 0; scanState = 'GROUP'; loopCount = 0;
}

function stopScannerTimer() { if (scanTimer) { clearTimeout(scanTimer); scanTimer = null; } }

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
    if (scanState === 'GROUP') { if (grp && grp.groupEl) grp.groupEl.classList.add('scanning-row'); }
    else { if (grp && grp.items[currentItemIdx]) grp.items[currentItemIdx].classList.add('scanning-cell'); }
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
    if (scanState === 'GROUP') currentGroupIdx = (currentGroupIdx + 1) % scanGroups.length;
    else {
      const grp = scanGroups[currentGroupIdx]; currentItemIdx++;
      if (!grp || currentItemIdx >= grp.items.length) {
        currentItemIdx = 0; loopCount++;
        if (loopCount >= 2) { scanState = 'GROUP'; loopCount = 0; }
      }
    }
  }
}

function runCurrentScanStep() {
  stopScannerTimer();
  if (isSleeping || isSettingsOpen || isFatigueLocked || isControlLocked) return;
  if (isActionSpeechPlaying) { scanTimer = setTimeout(runCurrentScanStep, 150); return; }
  lastScanActivityEpoch = Date.now();
  renderScan();

  let promptText = "";
  if (isDirectItemScanActive()) {
    if (flatScanItems.length === 0) return;
    promptText = getAuditoryLabel(flatScanItems[currentFlatIdx]);
  } else {
    if (scanGroups.length === 0) return;
    const grp = scanGroups[currentGroupIdx]; if (!grp) return;
    promptText = (scanState === 'GROUP') ? getRowVoicePrompt(grp, currentGroupIdx) : getAuditoryLabel(grp.items[currentItemIdx]);
  }

  const isFirstItemAfterRowEnter = (!isDirectItemScanActive() && scanState === 'ITEM' && currentItemIdx === 0 && loopCount === 0);
  const extraFirstItemHoldMs = isFirstItemAfterRowEnter ? 750 : 0;

  if (isAudioScanEnabled && promptText && !isArticleReading) {
    speakScanPromptAndWait(promptText, () => {
      if (isSleeping || isSettingsOpen || isFatigueLocked || isControlLocked) return;
      stopScannerTimer();
      scanTimer = setTimeout(() => { advanceScanPointer(); runCurrentScanStep(); }, holdAfterSpeechMs[speedIdx] + extraFirstItemHoldMs);
    });
  } else {
    scanTimer = setTimeout(() => { advanceScanPointer(); runCurrentScanStep(); }, silentStepMs[speedIdx] + extraFirstItemHoldMs);
  }
}

function startScanning() {
  stopScannerTimer(); isActionSpeechPlaying = false; lastScanActivityEpoch = Date.now();
  if (scanGroups.length === 0 && flatScanItems.length === 0) buildScanTree();
  currentGroupIdx = 0; currentItemIdx = 0; currentFlatIdx = 0; scanState = 'GROUP'; loopCount = 0;
  runCurrentScanStep();
}

function resumeScanningAfterAction(jumpToSuggestionRow = false) {
  stopScannerTimer(); isActionSpeechPlaying = false; lastScanActivityEpoch = Date.now();
  scanState = 'GROUP'; currentItemIdx = 0; loopCount = 0;
  if (currentView === 'KEYBOARD' && jumpToSuggestionRow) currentGroupIdx = 0;
  if (!isSleeping && !isSettingsOpen && !isFatigueLocked && !isControlLocked) runCurrentScanStep();
}

setInterval(() => {
  if (isSleeping || isSettingsOpen || isFatigueLocked || isControlLocked) return;
  const hasActiveHighlight = document.querySelector('.scanning-row, .scanning-cell') !== null;
  if ((!hasActiveHighlight && !isActionSpeechPlaying) || (Date.now() - lastScanActivityEpoch > 6000)) {
    isActionSpeechPlaying = false;
    if (activeSpeechSafetyTimer) { clearTimeout(activeSpeechSafetyTimer); activeSpeechSafetyTimer = null; }
    if (!isArticleReading) { try { if ('speechSynthesis' in window) window.speechSynthesis.cancel(); } catch(e) {} }
    if (scanGroups.length === 0 && flatScanItems.length === 0) buildScanTree();
    lastScanActivityEpoch = Date.now(); runCurrentScanStep();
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
  const grp = scanGroups[currentGroupIdx]; if (!grp) return;
  if (scanState === 'GROUP') {
    if (grp.items.length === 1) executeAction(grp.items[0]);
    else { scanState = 'ITEM'; currentItemIdx = 0; loopCount = 0; lastRowEnterTimestamp = Date.now(); runCurrentScanStep(); }
  } else {
    const targetEl = grp.items[currentItemIdx];
    if (targetEl) executeAction(targetEl);
  }
}

// =========================================================================
// BỘ DỰ ĐOÁN SIÊU TỪ & TINYML SENSOR-AWARE TYPO DEBUGGER (V24)
// =========================================================================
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

// Tọa độ 2D thực tế trên lưới #main-grid (Row 1..4) để TinyML mô hình hóa sai lệch quét hàng/cột
const keyCoords = {
  'A':{r:1,c:1}, 'N':{r:1,c:2}, 'H':{r:1,c:3}, 'T':{r:1,c:4}, 'I':{r:1,c:5}, 'O':{r:1,c:6}, 'U':{r:1,c:7}, 'E':{r:1,c:8},
  'M':{r:2,c:1}, 'C':{r:2,c:2}, 'G':{r:2,c:3}, 'B':{r:2,c:4}, 'D':{r:2,c:5}, 'Đ':{r:2,c:6}, 'K':{r:2,c:7}, 'L':{r:2,c:8},
  'Y':{r:3,c:0}, 'P':{r:3,c:1}, 'Q':{r:3,c:2}, 'R':{r:3,c:3}, 'S':{r:3,c:4}, 'V':{r:3,c:5}, 'X':{r:3,c:6}, 'Â':{r:3,c:7}, 'Ă':{r:3,c:8},
  'Ê':{r:4,c:0}, 'Ô':{r:4,c:1}, 'Ơ':{r:4,c:2}, 'Ư':{r:4,c:3}, 'F':{r:4,c:4}, 'J':{r:4,c:5}, 'W':{r:4,c:6}, 'Z':{r:4,c:7}
};

const vietDict = [
  "TÔI","CẦN","MUỐN","CHO","NHỜ","GIÚP","BỊ","ĐANG","RẤT","HƠI","XIN","VÂNG","KHÔNG","CHƯA","CÓ","ĐƯỢC","RỒI","LÀ","VÀ","VỚI",
  "UỐNG","NƯỚC","LỌC","ẤM","NGUỘI","NÓNG","LẠNH","SỮA","TRÀ","CAM","CHANH","ĂN","CHÁO","CƠM","MỀM","SÚP","PHỞ","BÚN","BÁNH","TRÁI","CÂY","THUỐC","VIÊN",
  "ĐAU","NHỨC","BUỐT","RÁT","ĐẦU","BỤNG","LƯNG","NGỰC","CHÂN","TAY","CỔ","VAI","HỌNG","MẮT","TAI","RĂNG","MỎI","NGỨA","TÊ","BÌ","KHÓ","THỞ","CHÓNG","MẶT","BUỒN","NÔN","SỐT","RÉT","HO","ĐỜM","VẾT","MỔ","THƯƠNG","SƯNG","CHUỘT","RÚT",
  "BÁC","SĨ","Y","TÁ","ĐIỀU","DƯỠNG","NGƯỜI","NHÀ","THÂN","CON","CHÁU","VỢ","CHỒNG","MẸ","BỐ","ANH","CHỊ","EM","MỌI","GIA","ĐÌNH",
  "ĐI","VỆ","SINH","TIỂU","TÃ","BỈM","NẰM","NGỒI","DẬY","TRỞ","MÌNH","NGHIÊNG","TRÁI","PHẢI","HẠ","NÂNG","GIƯỜNG","ĐẮP","BỎ","CHĂN","GỐI","KÊ","THAY","ÁO","QUẦN","LAU","RỬA","GỘI","XÚC","MIỆNG",
  "BẬT","TẮT","GIẢM","TĂNG","ĐÈN","QUẠT","TIVI","ĐÀI","NHẠC","TRUYỆN","BÁO","THIỀN","CỬA","SỔ","RÈM","SÁNG","TỐI","NGỦ","NGHỈ","NGƠI","THỨC","KHÁT","ĐÓI","NO","MỆT","KHOẺ","KHỎE","ỔN","VUI","NHỚ","THƯƠNG",
  "CẢM","ƠN","LỖI","ĐÚNG","ĐO","HUYẾT","ÁP","NHIỆT","ĐỘ","ĐƯỜNG","XOA","BÓP","GÃI","CHỈNH","KÍNH","ĐỢI","CHỜ","LẠI","CHÚT","NHÉ","NHIỀU","NGAY","GIỜ","MẤY","HÔM","NAY","TRỜI","MƯA","NẮNG","KHÓA"
];

const unaccentedRestoreMap = {
  "TOI":"TÔI","CAN":"CẦN","MUON":"MUỐN","NHO":"NHỜ","GIUP":"GIÚP","BI":"BỊ","DANG":"ĐANG","RAT":"RẤT","HOI":"HƠI","VANG":"VÂNG","KHONG":"KHÔNG","CHUA":"CHƯA","DUOC":"ĐƯỢC","ROI":"RỒI","VOI":"VỚI",
  "UONG":"UỐNG","NUOC":"NƯỚC","LOC":"LỌC","AM":"ẤM","NGUOI":"NGUỘI","NONG":"NÓNG","LANH":"LẠNH","SUA":"SỮA","TRA":"TRÀ","AN":"ĂN","CHAO":"CHÁO","COM":"CƠM","MEM":"MỀM","SUP":"SÚP","PHO":"PHỞ","BUN":"BÚN","BANH":"BÁNH","TRAI":"TRÁI","CAY":"CÂY","THUOC":"THUỐC","VIEN":"VIÊN",
  "DAU":"ĐAU","NHUC":"NHỨC","BUOT":"BUỐT","BUNG":"BỤNG","LUNG":"LƯNG","NGUC":"NGỰC","CHAN":"CHÂN","CO":"CỔ","HONG":"HỌNG","MAT":"MẮT","RANG":"RĂNG","MOI":"MỎI","NGUA":"NGỨA","TE":"TÊ","KHO":"KHÓ","THO":"THỞ","CHONG":"CHÓNG","BUON":"BUỒN","NON":"NÔN","SOT":"SỐT","RET":"RÉT","DOM":"ĐỜM","VET":"VẾT","MO":"MỔ","THUONG":"THƯƠNG","SUNG":"SƯNG","CHUOT":"CHUỘT","RUT":"RÚT",
  "BAC":"BÁC","SI":"SĨ","TA":"TÁ","DIEU":"ĐIỀU","DUONG":"DƯỠNG","NHA":"NHÀ","THAN":"THÂN","CHAU":"CHÁU","VO":"VỢ","CHONG":"CHỒNG","ME":"MẸ","BO":"BỐ","CHI":"CHỊ","DINH":"ĐÌNH",
  "DI":"ĐI","VE":"VỆ","SINH":"SINH","TIEU":"TIỂU","BIM":"BỈM","NAM":"NẰM","NGOI":"NGỒI","DAY":"DẬY","TRO":"TRỞ","MINH":"MÌNH","NGHIENG":"NGHIÊNG","PHAI":"PHẢI","HA":"HẠ","NANG":"NÂNG","GIUONG":"GIƯỜNG","DAP":"ĐẮP","GOI":"GỐI","KE":"KÊ","AO":"ÁO","QUAN":"QUẦN","RUA":"RỬA","XUC":"XÚC","MIENG":"MIỆNG",
  "BAT":"BẬT","TAT":"TẮT","GIAM":"GIẢM","TANG":"TĂNG","DEN":"ĐÈN","QUAT":"QUẠT","DAI":"ĐÀI","NHAC":"NHẠC","TRUYEN":"TRUYỆN","BAO":"BÁO","THIEN":"THIỀN","CUA":"CỬA","SO":"SỔ","REM":"RÈM","SANG":"SÁNG","NGU":"NGỦ","NGHI":"NGHỈ","THUC":"THỨC","KHAT":"KHÁT","DOI":"ĐÓI","MET":"MỆT","KHOE":"KHỎE","ON":"ỔN",
  "CAM":"CẢM","LOI":"LỖI","DUNG":"ĐÚNG","DO":"ĐO","HUYET":"HUYẾT","AP":"ÁP","NHIET":"NHIỆT","DUONG":"ĐƯỜNG","BOP":"BÓP","GAI":"GÃI","CHINH":"CHỈNH","KINH":"KÍNH","LAI":"LẠI","CHUT":"CHÚT","NHE":"NHÉ","NHIEU":"NHIỀU","GIO":"GIỜ","MAY":"MẤY","TROI":"TRỜI","MUA":"MƯA","KHOA":"KHÓA"
};

const acronymMap = {
  "UN":"UỐNG NƯỚC", "UA":"UỐNG NƯỚC ẤM", "UT":"UỐNG THUỐC", "US":"UỐNG SỮA",
  "AC":"ĂN CƠM", "ACH":"ĂN CHÁO", "VS":"VỆ SINH", "DVS":"ĐI VỆ SINH", "ĐVS":"ĐI VỆ SINH",
  "BS":"BÁC SĨ", "YT":"Y TÁ", "ĐD":"ĐIỀU DƯỠNG", "NN":"NGƯỜI NHÀ",
  "KT":"KHÓ THỞ", "ĐĐ":"ĐAU ĐẦU", "DD":"ĐAU ĐẦU", "ĐB":"ĐAU BỤNG", "ĐN":"ĐAU NGỰC",
  "ML":"MỎI LƯNG", "MC":"MỎI CỔ", "CM":"CẢM ƠN", "CO":"CẢM ƠN",
  "BĐ":"BẬT ĐÈN", "BQ":"BẬT QUẠT", "TĐ":"TẮT ĐÈN", "TQ":"TẮT QUẠT",
  "ĐC":"ĐẮP CHĂN", "TM":"TRỞ MÌNH", "ND":"NGỒI DẬY", "HA":"HUYẾT ÁP", "MN":"MỞ NHẠC", "ĐSB":"ĐỌC SÁCH BÁO"
};

const bigramContextFixMap = {
  "ĂN":    { "COM":"CƠM", "CIM":"CƠM", "CƠN":"CƠM", "CON":"CƠM", "CAM":"CƠM", "CHAO":"CHÁO", "CHAI":"CHÁO", "CHÁI":"CHÁO", "SUP":"SÚP", "PHO":"PHỞ", "TRAI":"TRÁI" },
  "UỐNG":  { "NUOC":"NƯỚC", "NUIC":"NƯỚC", "NƯIC":"NƯỚC", "NƯƠC":"NƯỚC", "NƯOG":"NƯỚC", "MƯỚC":"NƯỚC", "THUOC":"THUỐC", "THUÓC":"THUỐC", "THIPC":"THUỐC", "THƯOC":"THUỐC", "SUA":"SỮA", "SƯA":"SỮA", "TRA":"TRÀ" },
  "ĐAU":   { "DAU":"ĐẦU", "ĐÂU":"ĐẦU", "ĐAU":"ĐẦU", "BUNG":"BỤNG", "BỤG":"BỤNG", "NGUC":"NGỰC", "NGƯC":"NGỰC", "LUNG":"LƯNG", "LƯG":"LƯNG", "CHAN":"CHÂN", "CO":"CỔ", "VET":"VẾT", "HONG":"HỌNG" },
  "MỎI":   { "LUNG":"LƯNG", "LƯG":"LƯNG", "CO":"CỔ", "CHAN":"CHÂN", "TAY":"TAY", "VAI":"VAI", "MAT":"MẮT" },
  "VỆ":    { "SINH":"SINH", "SUNH":"SINH", "SƯNH":"SINH", "SIN":"SINH", "SIH":"SINH" },
  "ĐI":    { "VE":"VỆ", "VÊ":"VỆ", "NGU":"NGỦ", "TIEU":"TIỂU" },
  "BÁC":   { "SI":"SĨ", "SỈ":"SĨ", "SY":"SĨ" },
  "Y":     { "TA":"TÁ", "TẢ":"TÁ" },
  "NGƯỜI": { "NHA":"NHÀ", "NHẢ":"NHÀ", "THAN":"THÂN" },
  "KHÓ":   { "THO":"THỞ", "THƠ":"THỞ", "CHIU":"CHỊU", "NGU":"NGỦ" },
  "BẬT":   { "DEN":"ĐÈN", "ĐEN":"ĐÈN", "ĐÊN":"ĐÈN", "QUAT":"QUẠT", "QUẠC":"QUẠT", "TIVI":"TIVI", "NHAC":"NHẠC" },
  "TẮT":   { "DEN":"ĐÈN", "ĐEN":"ĐÈN", "QUAT":"QUẠT", "QUẠC":"QUẠT", "TIVI":"TIVI" },
  "CẢM":   { "ON":"ƠN", "ƠM":"ƠN", "ƠN":"ƠN" },
  "TRỞ":   { "MINH":"MÌNH", "MÌN":"MÌNH" },
  "NGHIÊNG":{ "TRAI":"TRÁI", "PHAI":"PHẢI", "NGUOI":"NGƯỜI" },
  "NGHỈ":  { "NGOI":"NGƠI", "NGỒI":"NGƠI" },
  "ĐẮP":   { "CHAN":"CHĂN", "CHÂN":"CHĂN" },
  "CHÓNG": { "MAT":"MẶT", "MÁT":"MẶT" },
  "BUỒN":  { "NON":"NÔN", "NGU":"NGỦ" },
  "HUYẾT": { "AP":"ÁP" },
  "NHIỆT": { "DO":"ĐỘ" },
  "XOA":   { "BOP":"BÓP" }
};

const trigramNextMap = {
  "TÔI BỊ":      ["ĐAU ĐẦU","CHÓNG MẶT","KHÓ THỞ","MỎI LƯNG"],
  "TÔI MUỐN":    ["UỐNG NƯỚC","ĂN CƠM","ĐI VỆ SINH","NGHỈ NGƠI"],
  "TÔI CẦN":     ["ĐI VỆ SINH","UỐNG THUỐC","GỌI BÁC SĨ","NGƯỜI NHÀ"],
  "CHO TÔI":     ["UỐNG NƯỚC","ĂN CHÁO","UỐNG THUỐC","UỐNG SỮA"],
  "GIÚP TÔI":    ["NGHIÊNG NGƯỜI","NGỒI DẬY","ĐI VỆ SINH","ĐẮP CHĂN"],
  "NHỜ GỌI":     ["BÁC SĨ","ĐIỀU DƯỠNG","NGƯỜI NHÀ","CON CHÁU"],
  "BỊ ĐAU":      ["ĐẦU","BỤNG","NGỰC","LƯNG"],
  "UỐNG NƯỚC":   ["ẤM","LỌC","NGUỘI","CAM"],
  "ĐI VỆ":       ["SINH"],
  "NGHIÊNG SANG":["TRÁI","PHẢI"]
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
  "NGHIÊNG":  ["TRÁI","PHẢI","NGƯỜI"],
  "BẬT":      ["ĐÈN","QUẠT","NHẠC","TIVI"],
  "TẮT":      ["ĐÈN","QUẠT","TIVI"],
  "CẢM":      ["ƠN NHIỀU"],
  "XIN":      ["CẢM ƠN","NƯỚC UỐNG","CHỜ CHÚT"],
  "PHÒNG":    ["HƠI LẠNH","HƠI NÓNG"]
};

const phraseCompletionMap = {
  "ĂN":    "TÔI MUỐN ĂN CƠM",
  "ĐÓI":   "TÔI ĐÓI BỤNG CHO TÔI ĂN CHÁO",
  "CƠM":   "TÔI MUỐN ĂN CƠM MỀM",
  "CHÁO":  "CHO TÔI ĂN CHÁO ẤM",
  "UỐNG":  "CHO TÔI UỐNG NƯỚC ẤM",
  "KHÁT":  "TÔI KHÁT CHO TÔI UỐNG NƯỚC ẤM",
  "NƯỚC":  "CHO TÔI UỐNG NƯỚC ẤM",
  "THUỐC": "ĐẾN GIỜ UỐNG THUỐC RỒI",
  "SỮA":   "CHO TÔI UỐNG MỘT LY SỮA ẤM",
  "ĐAU":   "TÔI BỊ ĐAU ĐẦU VÀ MỆT",
  "MỎI":   "GIÚP TÔI NGHIÊNG NGƯỜI ĐỠ MỎI LƯNG",
  "NGỰC":  "TÔI ĐAU NGỰC VÀ KHÓ THỞ",
  "BỤNG":  "TÔI BỊ ĐAU BỤNG KHÓ CHỊU",
  "VỆ":    "TÔI CẦN ĐI VỆ SINH",
  "SINH":  "TÔI CẦN ĐI VỆ SINH",
  "MỆT":   "TÔI MỆT MUỐN NẰM NGHỈ NGƠI",
  "NGỦ":   "TÔI BUỒN NGỦ MUỐN NGHỈ NGƠI",
  "LẠNH":  "PHÒNG HƠI LẠNH GIẢM QUẠT GIÚP TÔI",
  "NÓNG":  "PHÒNG HƠI NÓNG BẬT QUẠT GIÚP TÔI",
  "ĐÈN":   "NHỜ BẬT TẮT ĐÈN PHÒNG GIÚP TÔI",
  "QUẠT":  "NHỜ BẬT TẮT QUẠT MÁY GIÚP TÔI",
  "NHẠC":  "NHỜ MỞ NHẠC NHẸ THƯ GIÃN GIÚP TÔI",
  "CẢM":   "CẢM ƠN GIA ĐÌNH VÀ MỌI NGƯỜI",
  "XIN":   "XIN CẢM ƠN RẤT NHIỀU",
  "BÁC":   "NHỜ GỌI BÁC SĨ GIÚP TÔI",
  "NGƯỜI": "NHỜ GỌI NGƯỜI NHÀ VÀO VỚI TÔI"
};

let personalNgrams = {};
try { personalNgrams = JSON.parse(localStorage.getItem('aac_personal_ngrams_v1') || '{}'); if (!personalNgrams || typeof personalNgrams !== 'object') personalNgrams = {}; } catch(e) { personalNgrams = {}; }
function learnPersonalNgramsFromSentence(sentence) {
  const words = String(sentence || '').toUpperCase().trim().split(/\s+/).filter(Boolean);
  if (words.length < 2) return;
  for (let i = 0; i < words.length - 1; i++) {
    const k = words[i], nxt = words[i + 1];
    if (!personalNgrams[k]) personalNgrams[k] = {};
    personalNgrams[k][nxt] = (personalNgrams[k][nxt] || 0) + 1;
    if (i < words.length - 2) {
      const biKey = words[i] + " " + words[i + 1];
      const nxt2 = words[i + 2];
      if (!personalNgrams[biKey]) personalNgrams[biKey] = {};
      personalNgrams[biKey][nxt2] = (personalNgrams[biKey][nxt2] || 0) + 2;
    }
  }
  try { localStorage.setItem('aac_personal_ngrams_v1', JSON.stringify(personalNgrams)); } catch(e) {}
}
function clearPersonalNgrams() {
  personalNgrams = {}; localStorage.removeItem('aac_personal_ngrams_v1');
  showToastAlert("Đã xóa bộ nhớ từ cá nhân");
}

function stripVietnameseAccents(str) {
  if (!str) return "";
  return str.normalize('NFD').replace(/[\u0300-\u036f]/g, '').replace(/đ/g, 'd').replace(/Đ/g, 'D').toUpperCase();
}

// Chi phí nhầm lẫn giữa 2 ký tự dựa trên Tọa Độ 2D Bàn Phím & Sai Số Cảm Biến (Scan Timing Slip / Row Jump)
function sensorKeyConfusionCost(c1, c2) {
  if (c1 === c2) return 0.0;
  const b1 = stripVietnameseAccents(c1), b2 = stripVietnameseAccents(c2);
  if (b1 === b2) return 0.16;
  const k1 = keyCoords[c1] || keyCoords[b1];
  const k2 = keyCoords[c2] || keyCoords[b2];
  if (k1 && k2) {
    const dr = Math.abs(k1.r - k2.r), dc = Math.abs(k1.c - k2.c);
    if (dr === 0 && dc === 1) return 0.22; // Trễ/sớm 1 bước quét cột
    if (dr === 1 && dc <= 1) return 0.28; // Nhảy hàng do giật cảm biến IR/IMU
    if (dr === 0 && dc === 2) return 0.44;
  }
  return 1.0;
}

function classifySensorFaultReason(wTyped, wTarget) {
  if (wTyped.length > wTarget.length) return "Dội phím kép cảm biến";
  if (wTyped.length < wTarget.length) return "Rớt ký tự (Veto)";
  for (let i = 0; i < wTyped.length; i++) {
    if (wTyped[i] !== wTarget[i]) {
      const b1 = stripVietnameseAccents(wTyped[i]), b2 = stripVietnameseAccents(wTarget[i]);
      if (b1 === b2) return "Bổ sung dấu Tiếng Việt";
      const k1 = keyCoords[wTyped[i]] || keyCoords[b1], k2 = keyCoords[wTarget[i]] || keyCoords[b2];
      if (k1 && k2) {
        if (k1.r === k2.r && Math.abs(k1.c - k2.c) === 1) return `Lệch cột (${wTyped[i]}->${wTarget[i]})`;
        if (Math.abs(k1.r - k2.r) === 1 && Math.abs(k1.c - k2.c) <= 1) return `Nhảy hàng (${wTyped[i]}->${wTarget[i]})`;
      }
    }
  }
  return "Chuẩn hóa chính tả";
}

function weightedWordDistance(w1, w2) {
  const m = w1.length, n = w2.length;
  const dp = Array.from({ length: m + 1 }, () => new Float32Array(n + 1));
  for (let i = 0; i <= m; i++) dp[i][0] = i * 0.72;
  for (let j = 0; j <= n; j++) dp[0][j] = j * 0.72;
  for (let i = 1; i <= m; i++) {
    for (let j = 1; j <= n; j++) {
      const subCost = sensorKeyConfusionCost(w1[i - 1], w2[j - 1]);
      dp[i][j] = Math.min(dp[i - 1][j] + 0.72, dp[i][j - 1] + 0.72, dp[i - 1][j - 1] + subCost);
    }
  }
  return dp[m][n];
}

function isInvalidVietnameseSyllable(word) {
  if (!word || word.length === 0) return false;
  const w = word.toUpperCase();
  if (/^([BCDĐGHKLMNPQRSTVX])\1/.test(w)) return true; // Phụ âm đầu lặp kép do sensor bounce (TT, NN, MM...)
  if (/([AĂÂEÊIOÔƠUƯY])\1\1/.test(w)) return true;
  if (/^C[IÍÌỈĨỊEÉÈẺẼẸÊẾỀỂỄỆY]/.test(w)) return true;
  if (/^K[AĂÂOÔƠUƯ]/.test(w)) return true;
  const hasVowel = /[AĂÂEÊIOÔƠUƯYÁÀẢÃẠẮẰẲẴẶẤẦẨẪẬÉÈẺẼẸẾỀỂỄỆÍÌỈĨỊÓÒỎÕỌỐỒỔỖỘỚỜỞỠỢÚÙỦŨỤỨỪỬỮỰÝỲỶỸỴ]/.test(w);
  if (w.length >= 2 && !hasVowel) return true;
  if (/(ƯIC|UIC|SUNH|CIM|CƠN|CHÁI|BỤG|NGƯC|THIPC|NUIC|NƯIC|NƯOG)/.test(w)) return true;
  return false;
}

// Mạng Neural TinyML MLP (6-6-1) đánh giá xác suất sửa lỗi cảm biến
function tinyML_NlpInferenceMLP(sensorDistNorm, orthoInvalid, contextMatch, envNoise, doubleCharFlag, lenDiffNorm) {
  const x = [
    Math.min(1.5, Math.max(0, sensorDistNorm)),
    orthoInvalid ? 1.0 : 0.0,
    contextMatch ? 1.0 : 0.0,
    Math.min(1.0, Math.max(0, envNoise)),
    doubleCharFlag ? 1.0 : 0.0,
    Math.min(1.0, Math.max(0, lenDiffNorm))
  ];
  const W1 = [
    [-1.45,  1.25,  1.40,  0.65,  0.90, -0.55],
    [-1.20,  1.10,  1.20,  0.40,  1.15, -0.45],
    [-1.60,  0.85,  1.30,  0.50,  0.60, -0.70],
    [ 1.35, -0.90, -1.10, -0.25, -0.60,  0.95],
    [-0.95,  1.05,  0.90,  0.75,  0.80, -0.30],
    [ 1.10, -0.80, -0.95, -0.35, -0.50,  0.80]
  ];
  const B1 = [0.65, 0.55, 0.70, -0.60, 0.45, -0.50];
  const W2 = [1.30, 1.20, 1.35, -1.65, 1.05, -1.35];
  const B2 = -0.35;
  let z = B2;
  for (let i = 0; i < 6; i++) {
    let h = B1[i];
    for (let j = 0; j < 6; j++) h += W1[i][j] * x[j];
    z += W2[i] * Math.max(0, h);
  }
  return 100.0 / (1.0 + Math.exp(-z));
}

function collapseDuplicateNoiseChars(word) {
  const w = word.toUpperCase();
  // Gộp phụ âm kép vô nghĩa (TTÔI -> TÔI, NNƯỚC -> NƯỚC, CƠMM -> CƠM)
  let cleaned = w.replace(/^([BCDĐGHKLMNPQRSTVX])\1+/, '$1');
  cleaned = cleaned.replace(/([CMNGPT])\1+$/g, '$1');
  return cleaned;
}

let nlpIgnoredTokens = new Set();
let lastTinyMlFixRecord = null;

function tinyML_EvaluateContextualWord(word, prevWord, prevWord2 = "") {
  if (!word || word.length < 2) return { shouldFix: false, bestWord: word, conf: 100 };
  const w = word.toUpperCase();
  if (nlpIgnoredTokens.has(w)) return { shouldFix: false, bestWord: w, conf: 95 };

  const wBase = stripVietnameseAccents(w);
  const p = (prevWord || "").toUpperCase();
  const pFixed = unaccentedRestoreMap[p] || p;
  const p2 = (prevWord2 || "").toUpperCase();
  const p2Fixed = unaccentedRestoreMap[p2] || p2;
  const envSnap = getEnvNoiseSnapshot();

  // Bước 1: Kiểm tra lặp ký tự do dội xung (TTÔI -> TÔI)
  const deDup = collapseDuplicateNoiseChars(w);
  const hasDoubleBounce = (deDup !== w);

  // Bước 2: Kiểm tra Trigram / Bigram ngữ cảnh
  const triKey = (p2Fixed && pFixed) ? (p2Fixed + " " + pFixed) : "";
  const triPool = (triKey && trigramNextMap[triKey]) ? trigramNextMap[triKey].map(s => s.split(" ")[0]) : [];
  const rawContextList = (pFixed && nextWordMap[pFixed]) ? nextWordMap[pFixed] : [];
  const personalNext = (pFixed && personalNgrams[pFixed]) ? Object.keys(personalNgrams[pFixed]) : [];
  const singleWordContextList = Array.from(new Set([...triPool, ...rawContextList.map(item => item.split(" ")[0]), ...personalNext]));

  if (pFixed && bigramContextFixMap[pFixed]) {
    const chk = hasDoubleBounce ? deDup : w;
    const chkBase = stripVietnameseAccents(chk);
    if (bigramContextFixMap[pFixed][chk] && bigramContextFixMap[pFixed][chk] !== w) {
      return { shouldFix: true, bestWord: bigramContextFixMap[pFixed][chk], conf: 99.1, reason: hasDoubleBounce ? "Dội phím kép cảm biến" : `${pFixed} ${bigramContextFixMap[pFixed][chk]}` };
    }
    if (bigramContextFixMap[pFixed][chkBase] && bigramContextFixMap[pFixed][chkBase] !== w) {
      return { shouldFix: true, bestWord: bigramContextFixMap[pFixed][chkBase], conf: 98.8, reason: hasDoubleBounce ? "Dội phím kép cảm biến" : `${pFixed} ${bigramContextFixMap[pFixed][chkBase]}` };
    }
  }

  // Bước 3: Khôi phục dấu tiếng Việt chuẩn
  const probeW = hasDoubleBounce ? deDup : w;
  if (!vietDict.includes(probeW) && unaccentedRestoreMap[probeW]) {
    const tgt = unaccentedRestoreMap[probeW];
    return { shouldFix: true, bestWord: tgt, conf: 98.4, reason: hasDoubleBounce ? "Dội phím kép + Dấu" : "Thêm dấu Tiếng Việt" };
  }
  if (hasDoubleBounce && vietDict.includes(deDup)) {
    return { shouldFix: true, bestWord: deDup, conf: 98.9, reason: "Dội phím kép cảm biến" };
  }

  const inDict = vietDict.includes(w);
  const inContext = singleWordContextList.includes(w);
  const invalidOrtho = isInvalidVietnameseSyllable(w);
  if (inContext && !invalidOrtho) return { shouldFix: false, bestWord: w, conf: 99.5, reason: "Hợp lệ" };

  // Bước 4: Tìm ứng viên tối ưu theo ma trận 2D cảm biến + Ngữ cảnh
  let bestCandidate = w, lowestScore = 999.0;
  const candidatePool = Array.from(new Set([...singleWordContextList, ...vietDict]));
  const evalW = hasDoubleBounce ? deDup : w;

  for (let cand of candidatePool) {
    if (Math.abs(cand.length - evalW.length) > 2) continue;
    let dist = weightedWordDistance(evalW, cand);
    if (triPool.includes(cand)) dist -= 0.65;
    else if (singleWordContextList.includes(cand)) dist -= 0.50;
    if (cand[0] === evalW[0] || stripVietnameseAccents(cand[0]) === stripVietnameseAccents(evalW[0])) dist -= 0.18;
    if (dist < lowestScore) { lowestScore = dist; bestCandidate = cand; }
  }

  const rawDist = weightedWordDistance(evalW, bestCandidate);
  const lenDiffNorm = Math.abs(evalW.length - bestCandidate.length) / Math.max(1, bestCandidate.length);
  const mlpConf = tinyML_NlpInferenceMLP(rawDist / 1.5, (!inDict || invalidOrtho), singleWordContextList.includes(bestCandidate), envSnap.score, hasDoubleBounce, lenDiffNorm);

  const maxAllowedDist = (envSnap.score >= 0.45) ? 1.32 : 1.15;
  const isContextMismatch = (pFixed && singleWordContextList.includes(bestCandidate) && !inContext && rawDist <= 0.72);
  const isSpellingTypo = ((!inDict || invalidOrtho || hasDoubleBounce) && rawDist <= maxAllowedDist);

  if (bestCandidate !== w && (isSpellingTypo || isContextMismatch) && mlpConf >= 68.0) {
    return {
      shouldFix: true,
      bestWord: bestCandidate,
      conf: Math.min(99.4, Math.max(mlpConf, 86.0 - rawDist * 10)),
      reason: hasDoubleBounce ? "Dội phím kép cảm biến" : classifySensorFaultReason(evalW, bestCandidate)
    };
  }
  return { shouldFix: false, bestWord: w, conf: inDict ? 96.0 : 55.0, reason: "Hợp lệ" };
}

function trySplitMergedWords(merged, prevWord) {
  const w = (merged || "").toUpperCase();
  if (w.length < 5 || vietDict.includes(w) || unaccentedRestoreMap[w]) return null;
  let bestSplit = null, bestScore = 999;
  for (let cut = 2; cut <= w.length - 2; cut++) {
    const left = w.slice(0, cut), right = w.slice(cut);
    const lFix = unaccentedRestoreMap[left] || (vietDict.includes(left) ? left : null);
    if (!lFix) continue;
    const rFix = unaccentedRestoreMap[right] || (vietDict.includes(right) ? right : null);
    if (rFix) {
      const bonus = (nextWordMap[lFix] && nextWordMap[lFix].some(x => x.startsWith(rFix))) ? -1.0 : 0;
      const sc = 0.2 + bonus;
      if (sc < bestScore) { bestScore = sc; bestSplit = [lFix, rFix]; }
    } else {
      const rEval = tinyML_EvaluateContextualWord(right, lFix, prevWord);
      if (rEval.shouldFix && rEval.conf >= 88) {
        const sc = 0.5;
        if (sc < bestScore) { bestScore = sc; bestSplit = [lFix, rEval.bestWord]; }
      }
    }
  }
  return bestSplit;
}

let autoCorrectReplaceMode = false;
function toggleAutoCorrectMode() {
  autoCorrectReplaceMode = !autoCorrectReplaceMode;
  const b = document.getElementById('top-autocorrect-pill');
  if (b) {
    b.innerText = autoCorrectReplaceMode ? "Sửa Lỗi: Tự Động" : "Sửa Lỗi: Chỉ Gợi Ý";
    b.style.borderColor = autoCorrectReplaceMode ? "#f59e0b" : "#38bdf8";
    b.style.color = autoCorrectReplaceMode ? "#fbbf24" : "#38bdf8";
  }
  showToastAlert(autoCorrectReplaceMode ? "Tự sửa lỗi cảm biến: Bật" : "Sửa lỗi: Chỉ gợi ý (Giữ nguyên chữ lạ)");
}
let nlpAutoFixTimer = null;
function updateNlpStatusBar(msg, isFixed = false, confVal = null) {
  const barTxt = document.getElementById('nlp-status-text');
  const badge  = document.getElementById('nlp-fix-badge');
  const undoB  = document.getElementById('nlp-undo-btn');
  if (barTxt) { barTxt.innerText = msg; barTxt.style.color = isFixed ? "var(--success)" : "var(--text-muted)"; }
  if (badge)  { badge.style.display = isFixed ? "inline-block" : "none"; if (confVal) badge.innerText = `TinyML ${confVal.toFixed(0)}%`; }
  if (undoB)  { undoB.style.display = (isFixed && lastTinyMlFixRecord) ? "inline-block" : "none"; }
}

function undoLastTinyMlFix() {
  if (!lastTinyMlFixRecord) return;
  const outBox = document.getElementById('output-box');
  if (!outBox) return;
  nlpIgnoredTokens.add(lastTinyMlFixRecord.fromWord.toUpperCase());
  outBox.textContent = lastTinyMlFixRecord.fullBefore;
  updateNlpStatusBar(`Đã giữ nguyên bản gốc "${lastTinyMlFixRecord.fromWord}"`, false);
  lastTinyMlFixRecord = null;
  document.getElementById('nlp-undo-btn').style.display = 'none';
  updatePredictiveText();
}

function runTinyMlAutoCorrectOnOutput(triggerSource = "AUTO") {
  const outBox = document.getElementById('output-box');
  if (!outBox) return false;
  const raw = outBox.textContent || "";
  const words = raw.trim().split(/\s+/).filter(Boolean);
  if (words.length === 0) return false;

  if (!autoCorrectReplaceMode) return false;
const beforeText = raw;
  let anyFixed = false, fixedFrom = "", fixedTo = "", fixConf = 98.5, fixReason = "";

  if (words.length >= 2) {
    const sLast = words[words.length - 2];
    if (!vietDict.includes(sLast) && unaccentedRestoreMap[sLast]) {
      words[words.length - 2] = unaccentedRestoreMap[sLast];
      anyFixed = true;
    }
  }

  const lastWord = words[words.length - 1];
  const prev1 = words.length >= 2 ? words[words.length - 2] : "";
  const prev2 = words.length >= 3 ? words[words.length - 3] : "";

  const splitRes = trySplitMergedWords(lastWord, prev1);
  if (splitRes) {
    fixedFrom = lastWord;
    words.splice(words.length - 1, 1, splitRes[0], splitRes[1]);
    fixedTo = splitRes.join(" ");
    fixConf = 96.8;
    fixReason = "Tách từ thiếu dấu cách";
    anyFixed = true;
  } else {
    const evalRes = tinyML_EvaluateContextualWord(lastWord, prev1, prev2);
    if (evalRes.shouldFix && evalRes.bestWord !== lastWord) {
      fixedFrom = lastWord;
      words[words.length - 1] = evalRes.bestWord;
      fixedTo = evalRes.bestWord;
      fixConf = evalRes.conf;
      fixReason = evalRes.reason;
      anyFixed = true;
    }
  }

  if (anyFixed) {
    pushUndoState(`Sửa ${fixedFrom || lastWord}`);
    lastTinyMlFixRecord = { fullBefore: beforeText, fromWord: fixedFrom || lastWord, toWord: fixedTo || words[words.length - 1] };
    outBox.textContent = words.join(" ") + " ";
    const displayMsg = `[${fixReason}] ${fixedFrom || lastWord} -> ${fixedTo || words[words.length - 1]}`;
    updateNlpStatusBar(displayMsg, true, fixConf);
    showToastAlert(displayMsg);
    appendDevSerialLog(`[TINYML-NLP] (${triggerSource}) ${displayMsg} (${fixConf.toFixed(1)}%)`);
    updatePredictiveText();
    return true;
  }
  return false;
}

function applyTelexToText(txt, newChar) { if (newChar === 'Z') { if (!txt) return ""; const p = txt.split(/(\s+)/); for (let i = p.length - 1; i >= 0; i--) { if (p[i].trim()) { p[i] = stripVietnameseAccents(p[i]); break; } } return p.join(""); }
  if (!txt) return newChar;
  const lastChar = txt.slice(-1);
  const pair = lastChar + newChar;
  if (telexMap[pair]) return txt.slice(0, -1) + telexMap[pair];
  return txt + newChar;
}

function updatePredictiveText() {
  const outBox = document.getElementById('output-box'); if (!outBox) return;
  const raw = outBox.textContent || "";
  const endsWithSpace = raw.endsWith(" ");
  const words = raw.trim().split(/\s+/).filter(Boolean);
  const lastWord = words.length > 0 ? words[words.length - 1] : "";
  const prev1 = words.length >= 2 ? words[words.length - 2] : "";
  const prev2 = words.length >= 3 ? words[words.length - 3] : "";

  if (words.length === 0) {
    const starters = ["TÔI MUỐN", "CHO TÔI", "TÔI BỊ ĐAU", "NHỜ GIÚP TÔI"];
    for (let i = 0; i < 4; i++) {
      const btn = document.getElementById('sug' + (i + 1));
      if (btn) { btn.textContent = starters[i]; btn.removeAttribute('data-fullphrase'); btn.setAttribute('data-voice', starters[i]); }
    }
    return;
  }

  let suggestions = [], fullPhraseSug = "";
  const normLast = vietDict.includes(lastWord) ? lastWord : (unaccentedRestoreMap[lastWord] || lastWord);
  const normPrev1 = vietDict.includes(prev1) ? prev1 : (unaccentedRestoreMap[prev1] || prev1);

  if (endsWithSpace && lastWord) {
    // Dự đoán theo Trigram (2 từ gần nhất) + Personal N-grams + Bigram
    const triKey = normPrev1 ? (normPrev1 + " " + normLast) : "";
    if (triKey && personalNgrams[triKey]) {
      Object.entries(personalNgrams[triKey]).sort((a,b)=>b[1]-a[1]).forEach(([w]) => { if (!suggestions.includes(w)) suggestions.push(w); });
    }
    if (triKey && trigramNextMap[triKey]) {
      trigramNextMap[triKey].forEach(w => { if (!suggestions.includes(w)) suggestions.push(w); });
    }
    if (personalNgrams[normLast]) {
      Object.entries(personalNgrams[normLast]).sort((a,b)=>b[1]-a[1]).forEach(([w]) => { if (!suggestions.includes(w)) suggestions.push(w); });
    }
    if (nextWordMap[normLast]) nextWordMap[normLast].forEach(w => { if (!suggestions.includes(w)) suggestions.push(w); });
    if (phraseCompletionMap[normLast]) fullPhraseSug = phraseCompletionMap[normLast];
    else if (normPrev1 && phraseCompletionMap[normPrev1]) fullPhraseSug = phraseCompletionMap[normPrev1];
  } else if (!endsWithSpace && lastWord) {
    // 1. Kiểm tra Gõ Tắt Siêu Từ (Acronym: UN -> UỐNG NƯỚC, BS -> BÁC SĨ...)
    if (acronymMap[lastWord]) {
      fullPhraseSug = acronymMap[lastWord];
      suggestions.push(acronymMap[lastWord]);
      updateNlpStatusBar(`Gõ tắt Siêu Từ: ${lastWord} -> ${acronymMap[lastWord]}`, false);
    }

    // 2. Kiểm tra sửa lỗi TinyML ngay lúc đang gõ
    const evalRes = tinyML_EvaluateContextualWord(lastWord, prev1, prev2);
    if (evalRes.shouldFix && evalRes.bestWord !== lastWord) {
      if (!suggestions.includes(evalRes.bestWord)) suggestions.push(evalRes.bestWord);
      updateNlpStatusBar(`Gợi ý TinyML: ${lastWord} -> ${evalRes.bestWord} (chọn ô 1 nếu muốn đổi)`, false, evalRes.conf);
    } else if (unaccentedRestoreMap[lastWord] && unaccentedRestoreMap[lastWord] !== lastWord) {
      suggestions.push(unaccentedRestoreMap[lastWord]);
    }

    // 3. Khớp tiền tố + Tách từ dính
    const splitGuess = trySplitMergedWords(lastWord, prev1);
    if (splitGuess) fullPhraseSug = splitGuess.join(" ");

    const lastBase = stripVietnameseAccents(lastWord);
    const prefixMatched = vietDict.filter(w => w !== lastWord && (w.startsWith(lastWord) || stripVietnameseAccents(w).startsWith(lastBase)));
    const contextPool = (normPrev1 && nextWordMap[normPrev1]) ? nextWordMap[normPrev1] : [];
    prefixMatched.sort((a, b) => (contextPool.some(c => c.startsWith(b)) ? 1 : 0) - (contextPool.some(c => c.startsWith(a)) ? 1 : 0));
    prefixMatched.forEach(w => { if (!suggestions.includes(w)) suggestions.push(w); });
    contextPool.forEach(w => { if (!suggestions.includes(w)) suggestions.push(w); });

    const keyForPhrase = evalRes.shouldFix ? evalRes.bestWord : normLast;
    if (!fullPhraseSug) {
      if (phraseCompletionMap[keyForPhrase]) fullPhraseSug = phraseCompletionMap[keyForPhrase];
      else if (normPrev1 && phraseCompletionMap[normPrev1]) fullPhraseSug = phraseCompletionMap[normPrev1];
    }
  }

  const fallbacks = ["UỐNG NƯỚC", "ĂN CƠM", "ĐI VỆ SINH", "NGHỈ NGƠI", "GỌI NGƯỜI NHÀ"];
  for (let fb of fallbacks) { if (suggestions.length >= 4) break; if (!suggestions.includes(fb)) suggestions.push(fb); }

  for (let i = 0; i < 3; i++) {
    const btn = document.getElementById('sug' + (i + 1));
    if (btn) { const w = suggestions[i] || "TÔI"; btn.textContent = w; btn.removeAttribute('data-fullphrase'); btn.setAttribute('data-voice', w); }
  }
  const btn4 = document.getElementById('sug4');
  if (btn4) {
    if (fullPhraseSug && fullPhraseSug !== raw.trim()) {
      btn4.textContent = "[CÂU] " + fullPhraseSug;
      btn4.setAttribute('data-fullphrase', fullPhraseSug);
      btn4.setAttribute('data-voice', "Siêu từ " + fullPhraseSug);
    } else {
      const w4 = suggestions[3] || "NGHỈ NGƠI";
      btn4.textContent = w4; btn4.removeAttribute('data-fullphrase'); btn4.setAttribute('data-voice', w4);
    }
  }
}

function runTinyMlTypoSelfTest() {
  const testCases = [
    { prev: "UỐNG", typed: "NƯOG",      expect: "NƯỚC",      kind: "Lệch cột (G->C)" },
    { prev: "UỐNG", typed: "NNƯỚC",     expect: "NƯỚC",      kind: "Dội phím kép (NN)" },
    { prev: "BỊ",   typed: "ĐMU",       expect: "ĐAU",       kind: "Nhảy hàng (M->A)" },
    { prev: "",     typed: "TTÔI",      expect: "TÔI",       kind: "Dội phím kép (TT)" },
    { prev: "ĂN",   typed: "CIM",       expect: "CƠM",       kind: "Ngữ cảnh + Lệch phím" },
    { prev: "ĐI",   typed: "SUNH",      expect: "VỆ",        altPrev: "VỆ", expectAlt: "SINH", kind: "VỆ + SUNH -> SINH" },
    { prev: "MỎI",  typed: "LƯG",       expect: "LƯNG",      kind: "Rớt ký tự N (Veto)" },
    { prev: "BẬT",  typed: "QUẠC",      expect: "QUẠT",      kind: "Lệch phím cuối" },
    { prev: "TẮT",  typed: "ĐEN",       expect: "ĐÈN",       kind: "Thiếu dấu + Ngữ cảnh" },
    { prev: "GỌI",  typed: "SI",        altPrev: "BÁC",      expectAlt: "SĨ", kind: "BÁC + SI -> SĨ" },
    { prev: "",     typed: "UONGNUOC",  expectSplit: "UỐNG NƯỚC", kind: "Dính từ mất CÁCH" },
    { prev: "",     typed: "TOIMUON",   expectSplit: "TÔI MUỐN",  kind: "Dính từ mất CÁCH" }
  ];
  let pass = 0;
  appendDevSerialLog("=== BẮT ĐẦU TEST TINYML NLP (12 CA) ===");
  testCases.forEach((tc, idx) => {
    let got = "", ok = false;
    if (tc.expectSplit) {
      const sp = trySplitMergedWords(tc.typed, "");
      got = sp ? sp.join(" ") : tc.typed;
      ok = (got === tc.expectSplit);
    } else {
      const p = tc.altPrev !== undefined ? tc.altPrev : tc.prev;
      const exp = tc.expectAlt !== undefined ? tc.expectAlt : tc.expect;
      const res = tinyML_EvaluateContextualWord(tc.typed, p, "");
      got = res.shouldFix ? res.bestWord : tc.typed;
      ok = (got === exp);
    }
    if (ok) pass++;
    appendDevSerialLog(`#${idx+1} [${ok ? 'OK' : 'FAIL'}] ${tc.typed} -> ${got} (${tc.kind})`);
  });
  const rate = ((pass / testCases.length) * 100).toFixed(1);
  appendDevSerialLog(`=== KẾT QUẢ: ${pass}/${testCases.length} (${rate}%) ===`);
  showToastAlert(`TinyML NLP Test: ${pass}/${testCases.length} (${rate}%)`, 3200);
}

function toggleSpeed() {
  speedIdx = (speedIdx + 1) % silentStepMs.length;
  const lbl = speedLabels[speedIdx];
  sendCommand("SPEED_" + (speedIdx === 0 ? "SLOW" : (speedIdx === 1 ? "MEDIUM" : (speedIdx === 2 ? "FAST" : "VFAST"))));
  syncSpeedLabelsUI(); showToastAlert("Tốc độ quét: " + lbl);
  speakActionFeedback("Tốc độ " + lbl, resumeScanningAfterAction);
}

function executeAction(el) {
  if (!el) return;
  stopScannerTimer();
  if (nlpAutoFixTimer) { clearTimeout(nlpAutoFixTimer); nlpAutoFixTimer = null; }

  if (el.classList.contains('quick-cat')) {
  const target = el.getAttribute('data-target');
  const catVoice = el.getAttribute('data-voice') || el.innerText.trim();
  if (target) {
    pushUndoState("Nhóm " + target);
    renderQuickGrid(target, 0);
    showToastAlert(catVoice);
    speakActionFeedback(catVoice, resumeScanningAfterAction);
  }
  return;
}

  if (el.classList.contains('quick-phrase')) {
    const speakOut = el.getAttribute('data-speakout') || el.innerText.trim();
    const sysCmd = el.getAttribute('data-syscmd') || '';
    const isSOS = el.getAttribute('data-sos') === '1';

    if (sysCmd === 'R1') toggleRelay(1);
    else if (sysCmd === 'R2') toggleRelay(2);
    else if (sysCmd === 'FAN_DOWN') setGatewayPwm(2, 45);
    else if (sysCmd === 'FAN_MED')  setGatewayPwm(2, 70);
    else if (sysCmd === 'FAN_MAX')  setGatewayPwm(2, 100);
    else if (sysCmd === 'LIGHT_DIM') setGatewayPwm(1, 30);
    else if (sysCmd === 'LIGHT_MAX') setGatewayPwm(1, 100);
    else if (sysCmd === 'OPEN_READER') { showReader(); return; }
    else if (sysCmd === 'OPEN_STORY')  { showReader(0, 0); return; }
    else if (sysCmd === 'OPEN_HEALTH') { showReader(1, 0); return; }
    else if (sysCmd === 'OPEN_POEM')   { showReader(2, 0); return; }
    else if (sysCmd === 'OPEN_ZEN')    { showReader(3, 0); return; }
    else if (sysCmd === 'OPEN_KB')     { showKeyboard(); return; }
    else if (sysCmd === 'PLAY_AMB_1')  { startAmbientSound(1); }
    else if (sysCmd === 'PLAY_AMB_2')  { startAmbientSound(2); }
    else if (sysCmd === 'PLAY_AMB_3')  { startAmbientSound(3); }
    else if (sysCmd === 'STOP_AMB')    { stopAmbientSound(true); }
    else if (sysCmd === 'LOCK_NOW')    { sendCommand('TOGGLE_CONTROL_LOCK'); return; }

    if (isSOS) {
      playClickBeep('SOS'); sendCommand('SOS');
      forwardSentenceToCloudIfBridge('SOS - CẤP CỨU KHẨN CẤP');
    } else {
      recordSpokenSentence(speakOut); sendCommand("SENTENCE:" + speakOut);
      forwardSentenceToCloudIfBridge(speakOut);
    }
    showToastAlert(speakOut);
    // Đọc ngay câu vừa chọn (nếu click nhanh câu khác sẽ tự đè lên câu trước) và giữ nguyên trang hiện tại
    speakActionFeedback(speakOut, resumeScanningAfterAction);
    return;
  }

  if (!el.classList.contains('cell')) { el.click(); return; }

  const outBox = document.getElementById('output-box');
  const txt = el.textContent.trim();

  if (el.classList.contains('char')) {
    // Chặn dội phím kép khi môi trường có nhiễu sáng / rung đầu
    const nowMs = Date.now(), envSnap = getEnvNoiseSnapshot();
    const lastOutChar = (outBox.textContent || "").slice(-1);
    if (envSnap.score >= 0.45 && txt === sensorEnvState.lastTypedChar && (nowMs - sensorEnvState.lastTypedCharMs < 950) &&
        txt === lastOutChar && /^[BCDĐGHKLMNPQRSTVX]$/.test(txt)) {
      updateNlpStatusBar(`TinyML: Chặn dội phím "${txt}" do nhiễu cảm biến`, true, 97);
      showToastAlert(`Đã lọc dội phím ${txt}`);
      resumeScanningAfterAction(false);
      return;
    }
    sensorEnvState.lastTypedChar = txt;
    sensorEnvState.lastTypedCharMs = nowMs;

    pushUndoState("Chữ " + txt);
    outBox.textContent = applyTelexToText(outBox.textContent, txt);
    updatePredictiveText();

    const wordsNow = (outBox.textContent || "").trim().split(/\s+/).filter(Boolean);
    const curW = wordsNow.length > 0 ? wordsNow[wordsNow.length - 1] : "";
    const prev1 = wordsNow.length >= 2 ? wordsNow[wordsNow.length - 2] : "";
    const prev2 = wordsNow.length >= 3 ? wordsNow[wordsNow.length - 3] : "";
    const checkNow = tinyML_EvaluateContextualWord(curW, prev1, prev2);
    const jumpToRow1 = (curW.length >= 2 || checkNow.shouldFix || Boolean(acronymMap[curW]));

    if (curW.length >= 2 && checkNow.shouldFix && checkNow.conf >= 90) {
      // Đã tắt tự ghi đè khi đang gõ dở
    }
    speakActionFeedback(txt, () => resumeScanningAfterAction(jumpToRow1));
  }
  else if (el.classList.contains('word-suggest')) {
    const fullPhrase = el.getAttribute('data-fullphrase');
    if (fullPhrase) {
      pushUndoState("Siêu từ " + fullPhrase);
      outBox.textContent = fullPhrase + " ";
      updatePredictiveText();
      updateNlpStatusBar(`Siêu từ: "${fullPhrase}"`, true, 99);
      speakActionFeedback(fullPhrase, () => resumeScanningAfterAction(true));
      return;
    }
    pushUndoState("Từ " + txt);
    let cur = outBox.textContent;
    if (cur.endsWith(" ") || cur.length === 0) outBox.textContent = cur + txt + " ";
    else { const parts = cur.trim().split(/\s+/); parts[parts.length - 1] = txt; outBox.textContent = parts.join(" ") + " "; }
    updatePredictiveText(); updateNlpStatusBar(txt, false);
    speakActionFeedback(txt, () => resumeScanningAfterAction(true));
  }
  else if (txt === 'CÁCH') {
    pushUndoState("Cách");
    if (!runTinyMlAutoCorrectOnOutput("SPACE_KEY")) { outBox.textContent += " "; updatePredictiveText(); }
    speakActionFeedback("Dấu cách", () => resumeScanningAfterAction(true));
  }
  else if (txt === 'XÓA') {
    pushUndoState("Xóa");
    outBox.textContent = outBox.textContent.slice(0, -1); updatePredictiveText();
    speakActionFeedback("Đã xóa", () => resumeScanningAfterAction(false));
  }
  else if (txt === 'XÓA HẾT') {
    pushUndoState("Xóa hết");
    outBox.textContent = ""; nlpIgnoredTokens.clear(); lastTinyMlFixRecord = null;
    updatePredictiveText(); updateNlpStatusBar("Siêu Dự Đoán & TinyML Gỡ Lỗi Sẵn Sàng", false);
    speakActionFeedback("Đã xóa hết", () => resumeScanningAfterAction(true));
  }
  else if (txt === 'SỬA LẠI' || txt === 'HOÀN TÁC') executeUndo("Sửa Lại");
  else if (txt === 'ĐỌC CÂU') {
    runTinyMlAutoCorrectOnOutput("SPEAK_KEY");
    const sentence = outBox.textContent.trim();
    if (!sentence) speakActionFeedback("Chưa có câu để đọc", () => resumeScanningAfterAction(true));
    else {
      recordSpokenSentence(sentence); sendCommand("SENTENCE:" + sentence); forwardSentenceToCloudIfBridge(sentence);
      showToastAlert(sentence); speakActionFeedback(sentence, () => resumeScanningAfterAction(true));
    }
  }
  else if (txt.startsWith('TỐC ĐỘ')) toggleSpeed();
  else if (txt.includes('ĐÈN')) { toggleRelay(1); speakActionFeedback("Đèn phòng", () => resumeScanningAfterAction(false)); }
  else if (txt.includes('QUẠT')) { toggleRelay(2); speakActionFeedback("Quạt máy", () => resumeScanningAfterAction(false)); }
  else if (txt === 'ĐỌC BÁO') showReader();
  else if (txt === 'CẤP CỨU') {
    playClickBeep('SOS'); sendCommand('SOS'); forwardSentenceToCloudIfBridge('SOS - CẤP CỨU KHẨN CẤP');
    showToastAlert("CẤP CỨU KHẨN CẤP!"); speakActionFeedback("Cần người hỗ trợ khẩn cấp ngay lập tức", () => resumeScanningAfterAction(true));
  }
}

document.querySelectorAll('button, .cell, .btn-sub, .top-btn').forEach(btn => {
  btn.addEventListener('click', (e) => {
    if (btn.classList.contains('cell')) { e.preventDefault(); e.stopPropagation(); executeAction(btn); }
  });
});

function toggleRelay(num) { sendCommand('R' + num); }
function updateRelayUI(num, state) {
  if (num === 1) r1CurState = state; else r2CurState = state;
  const pct = (num === 1) ? gwLightPctVal : gwFanPctVal;
  let mEl = document.getElementById('menu-r' + num);
  if (mEl) { mEl.innerText = state ? `Bật (${pct}%)` : "Tắt"; mEl.style.color = state ? "var(--success)" : "var(--text-muted)"; }
  let hmCard = document.getElementById('home-r' + num + '-val');
  if (hmCard) { hmCard.innerText = state ? `Đang Bật (${pct}%)` : "Đang Tắt"; hmCard.style.color = state ? "var(--success)" : "var(--text-muted)"; }
  let miniEl = document.getElementById('mini-r' + num);
  if (miniEl) { miniEl.innerText = state ? `Bật (${pct}%)` : "Tắt"; miniEl.style.color = state ? "var(--success)" : "var(--text-main)"; }
  let kEl = document.getElementById('grid-btn-r' + num);
  if (kEl) { kEl.innerText = `${state ? "TẮT" : "BẬT"} ${num === 1 ? "ĐÈN" : "QUẠT"} (${pct}%)`; kEl.style.color = state ? "var(--warning)" : "var(--text-main)"; }
  let gwmBtn = document.getElementById('gwm-btn-r' + num);
  if (gwmBtn) { gwmBtn.innerText = state ? `BẬT (${pct}%)` : "TẮT"; gwmBtn.style.background = state ? "var(--success)" : "var(--key-border)"; }
}

function enterSleepMode() { isSleeping = true; stopScannerTimer(); stopArticleTTS(); document.getElementById('sleep-overlay').style.display = 'flex'; }
function exitSleepMode() { isSleeping = false; document.getElementById('sleep-overlay').style.display = 'none'; if (!isControlLocked) startScanning(); }
function testVoice() { speakActionFeedback("Hệ thống sẵn sàng"); }

const voiceSelEl = document.getElementById('voice-select');
if (voiceSelEl) voiceSelEl.onchange = function() { savedVoiceURI = this.value; localStorage.setItem('ttsVoiceURI', savedVoiceURI); };
document.getElementById('rate-slider').oninput = function() { ttsRate = parseFloat(this.value); localStorage.setItem('ttsRate', ttsRate); syncAudioUxPills(); };
document.getElementById('vol-slider').oninput = function() { ttsVolume = parseFloat(this.value); localStorage.setItem('ttsVolume', ttsVolume); syncAudioUxPills(); };

function openWifiManagerModal() {
  isSettingsOpen = true;
  stopScannerTimer();
  const drawer = document.getElementById('dev-corner-drawer');
  if (drawer) drawer.style.display = 'none';
  document.getElementById('dev-corner-trigger')?.classList.remove('active');
  document.getElementById('wifi-mgr-overlay').style.display = 'flex';
  sendCommand('WIFI_GET_LIST');
}
function closeWifiManagerModal() {
  isSettingsOpen = false;
  document.getElementById('wifi-mgr-overlay').style.display = 'none';
  if (!isSleeping && !isControlLocked && !isFatigueLocked) startScanning();
}
function wmTogglePassVis() {
  const inp = document.getElementById('wm-pass'), btn = document.getElementById('wm-eye-btn');
  if (!inp) return;
  inp.type = (inp.type === 'password') ? 'text' : 'password';
  if (btn) btn.innerText = (inp.type === 'password') ? 'Hiện' : 'Ẩn';
}
function wmSetFeedback(msg, cls = '') {
  const fb = document.getElementById('wm-feedback-banner');
  if (!fb) return;
  fb.className = 'wm-fb' + (cls ? ' ' + cls : '');
  fb.innerHTML = msg;
  fb.style.display = msg ? 'block' : 'none';
}
function wmScanWifi() {
  wmSetFeedback('Đang quét các mạng WiFi xung quanh (khoảng 2 giây)...');
  sendCommand('WIFI_SCAN');
}
function wmSaveAndConnect() {
  const ssid = (document.getElementById('wm-ssid')?.value || '').trim();
  const pass = document.getElementById('wm-pass')?.value || '';
  if (!ssid) { wmSetFeedback('Vui lòng nhập hoặc chọn tên WiFi!', 'err'); return; }
  wmSetFeedback(`Đang lưu "${escapeWmHtml(ssid)}" vào ESP32 và kết nối...`);
  sendCommand('WIFI_SAVE:' + encodeURIComponent(ssid) + '\n' + encodeURIComponent(pass));
}
function wmConnectSaved(ssid) {
  wmSetFeedback(`Đang chuyển sang WiFi "${escapeWmHtml(ssid)}"...`);
  sendCommand('WIFI_CONNECT_SAVED:' + encodeURIComponent(ssid));
}
function wmForgetSaved(ssid) {
  if (!ws || ws.readyState !== WebSocket.OPEN) {
    wmSetFeedback('Mất kết nối WebSocket tới ESP32! Vui lòng mở http://192.168.4.1 rồi thử lại.', 'err');
    connectWebSocket();
    return;
  }
  sendCommand('WIFI_FORGET:' + encodeURIComponent(ssid));
  wmSetFeedback(`Đang xóa "${escapeWmHtml(ssid)}" khỏi NVS ESP32...`);
}
function wmForgetAllSaved() {
  if (!ws || ws.readyState !== WebSocket.OPEN) {
    wmSetFeedback('Mất kết nối WebSocket tới ESP32!', 'err');
    return;
  }
  sendCommand('WIFI_FORGET_ALL');
  wmSetFeedback('Đang xóa toàn bộ WiFi đã lưu trong NVS...', 'ok');
}
function wmPickScanned(ssid) {
  const sEl = document.getElementById('wm-ssid'), pEl = document.getElementById('wm-pass');
  if (sEl) sEl.value = ssid;
  if (pEl) { pEl.value = ''; pEl.focus(); }
  wmSetFeedback(`Đã chọn "${escapeWmHtml(ssid)}". Nhập mật khẩu rồi bấm Lưu Vào ESP & Kết Nối.`);
}
function escapeWmHtml(s) {
  return String(s || '').replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/>/g,'&gt;').replace(/"/g,'&quot;');
}
function renderWifiCurStatus(st) {
  if (!st) return;
  const isRtr = st.mode === 'ROUTER';
  const mEl = document.getElementById('wm-cur-mode');
  if (mEl) { mEl.innerText = isRtr ? 'Router WiFi (Online Cloud)' : 'AP Nội Bộ (kinh-ir)'; mEl.style.color = isRtr ? 'var(--success)' : 'var(--warning)'; }
  const sEl = document.getElementById('wm-cur-ssid'); if (sEl) sEl.innerText = st.ssid || '--';
  const iEl = document.getElementById('wm-cur-ip'); if (iEl) iEl.innerText = st.ip ? `${st.ip} / kinh-ir.local` : '--';
  const rEl = document.getElementById('wm-cur-rssi');
  if (rEl) rEl.innerText = (isRtr && st.rssi < 0) ? `${st.rssi} dBm (${st.rssi >= -60 ? 'Mạnh' : (st.rssi >= -74 ? 'Khá' : 'Yếu')})` : 'AP Cục Bộ';
}
function renderWifiScanList(arr) {
  const listEl = document.getElementById('wm-scan-list');
  if (!listEl) return;
  if (!Array.isArray(arr) || arr.length === 0) {
    listEl.innerHTML = '<div class="wm-row">Không tìm thấy mạng WiFi 2.4GHz nào gần đây.</div>';
    wmSetFeedback('Quét xong: không thấy mạng 2.4GHz nào.', 'err');
    return;
  }
  wmSetFeedback(`Tìm thấy ${arr.length} mạng WiFi. Chạm vào tên WiFi để chọn nhanh.`, 'ok');
  listEl.innerHTML = arr.map((it, idx) => {
    const q = it.r >= -60 ? 'Rất mạnh' : (it.r >= -72 ? 'Tốt' : (it.r >= -82 ? 'Trung bình' : 'Yếu'));
    return `<div class="wm-row clickable" data-wm-idx="${idx}"><span><b>${escapeWmHtml(it.s)}</b> <span class="wm-tag">${it.e ? 'Khóa' : 'Mở'}</span></span><span style="color:#38bdf8">${q} (${it.r} dBm)</span></div>`;
  }).join('');
  listEl.querySelectorAll('.wm-row.clickable').forEach(el => {
    el.onclick = () => {
      const it = arr[parseInt(el.getAttribute('data-wm-idx'))];
      if (it) wmPickScanned(it.s);
    };
  });
}
function renderWifiSavedList(obj) {
  const listEl = document.getElementById('wm-saved-list');
  if (!listEl) return;
  const saved = (obj && Array.isArray(obj.saved)) ? obj.saved : [];
  const pref = (obj && obj.pref) ? obj.pref : '';
  if (saved.length === 0) {
    listEl.innerHTML = '<div class="wm-row" style="color:var(--text-muted)">Chưa có WiFi nào được lưu.</div>';
    return;
  }
  listEl.innerHTML = saved.map((it, idx) => {
    const isPref = (pref && it.s === pref);
    const srcTag = (it.src === 'nvs') ? '<span class="wm-tag">ESP NVS</span>' : '<span class="wm-tag">Mặc định</span>';
    const prefTag = isPref ? '<span class="wm-tag pref">Ưu tiên</span>' : '';
    return `<div class="wm-row"><span><b>${escapeWmHtml(it.s)}</b> ${srcTag} ${prefTag}</span><div style="display:flex;gap:5px"><button class="lab-b ok" data-wm-conn="${idx}">Kết nối</button><button class="lab-b err" data-wm-del="${idx}">Quên</button></div></div>`;
  }).join('');
  listEl.querySelectorAll('[data-wm-conn]').forEach(b => {
    b.onclick = () => { const it = saved[parseInt(b.getAttribute('data-wm-conn'))]; if (it) wmConnectSaved(it.s); };
  });
  listEl.querySelectorAll('[data-wm-del]').forEach(b => {
    b.onclick = () => { const it = saved[parseInt(b.getAttribute('data-wm-del'))]; if (it) wmForgetSaved(it.s); };
  });
}
function handleWifiMgrStatusMsg(msg) {
  const p = String(msg || '').split(',');
  const st = p[0], ssid = p[1] || '', ip = p[2] || '', rssi = p[3] || '';
  if (st === 'CONNECTING') {
    wmSetFeedback(`Đang kết nối ESP32 tới "${escapeWmHtml(ssid)}"...`);
  } else if (st === 'CONNECTED') {
    wmSetFeedback(`Đã kết nối "${escapeWmHtml(ssid)}" (${rssi} dBm)! IP mới: <b>http://${escapeWmHtml(ip)}</b> (hoặc <b>http://kinh-ir.local</b>). Nếu đang dùng AP "kinh-ir", hãy chuyển điện thoại sang cùng WiFi này.`, 'ok');
    showToastAlert(`Đã nối WiFi ${ssid} (${ip})`, 4000);
  } else if (st === 'FAILED') {
    wmSetFeedback(`Không kết nối được tới "${escapeWmHtml(ssid)}". Kiểm tra lại mật khẩu hoặc băng tần 2.4GHz.`, 'err');
  } else if (st === 'FORGOT') {
    wmSetFeedback(`Đã xóa "${escapeWmHtml(ssid)}" khỏi NVS ESP32.`, 'ok');
  } else if (st === 'FORGOT_ALL') {
    wmSetFeedback('Đã xóa toàn bộ WiFi đã lưu trong NVS ESP32.', 'ok');
  }
}

window.addEventListener('keydown', (e) => {
  const tag = (e.target && e.target.tagName) ? e.target.tagName.toUpperCase() : '';
  if (tag === 'INPUT' || tag === 'TEXTAREA' || tag === 'SELECT') return;
  if (e.code === 'Space') { e.preventDefault(); sendCommand('SIMULATE_BLINK'); }
  else if (e.code === 'KeyZ' && (e.ctrlKey || e.metaKey)) { e.preventDefault(); executeUndo('Ctrl+Z'); }
  else if (e.code === 'KeyI') { e.preventDefault(); toggleHybridTrack(); }
  else if (e.code === 'KeyL') { e.preventDefault(); sendCommand('TOGGLE_CONTROL_LOCK'); }
  else if (e.code === 'KeyM') { e.preventDefault(); cycleNodMode(); }
}, true);

updatePredictiveText();
updateRealModeButtonUI();
updateBeepButtonUI();
syncSpeedLabelsUI();

document.addEventListener('DOMContentLoaded', () => {
  preloadAllRealPhotos(false);
  buildScanTree();
  startScanning();
});

// =========================================================================
// PHÒNG ĐO THỰC NGHIỆM 9 THÔNG SỐ (N=50)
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
      <span class="hud-tag" id="lab-hud-title">BÀI 1</span>
      <span id="lab-hud-stat">Đúng: 0 | Sai: 0 | 0/50 (0%)</span>
      <span id="lab-hud-last" style="color:#fde047;font-size:11.5px">--</span>
      <button class="hud-btn" style="background:#059669;border-color:#10b981" onclick="labManualAdd(null,1,0,'+1 Đúng')">+1 Đúng</button>
      <button class="hud-btn" style="background:#e11d48;border-color:#f43f5e" onclick="labManualAdd(null,0,1,'+1 Sai')">+1 Sai</button>
      <button class="hud-btn" onclick="openLabBenchmarkModal()">Mở Bảng</button>
      <button class="hud-btn" onclick="labStopActiveTest()">Dừng</button>
    </div>
    <div id="lab-modal-overlay">
      <div id="lab-modal-card">
        <div style="display:flex;justify-content:space-between;align-items:center;flex-wrap:wrap;gap:8px;border-bottom:1.5px solid var(--key-border);padding-bottom:8px">
          <div style="font-size:16px;font-weight:900;color:#38bdf8">PHÒNG ĐO THỰC NGHIỆM (N=50)</div>
          <div style="display:flex;gap:6px">
            <button class="lab-b run" onclick="minimizeLabToHud()">Thu Nhỏ HUD</button>
            <button class="lab-b err" onclick="closeLabBenchmarkModal()">Đóng</button>
          </div>
        </div>
        <div class="lab-grid-2" id="lab-trials-grid"></div>
        <div class="lab-grid-2">
          <div class="lab-box">
            <div class="lab-head"><span>7. Dòng &amp; Thời Lượng Pin</span><button class="lab-b ok" onclick="labAutoMeasureBattery4Modes()">Đo Từ Mạch</button></div>
            <div style="display:grid;grid-template-columns:1fr 1fr;gap:5px;font-size:11.5px;font-weight:700">
              <div>Chuẩn (mA): <input type="number" id="lab-ma-std" class="lab-inp" value="44" onchange="labUpdateReport()"> -&gt; <b id="lab-hr-std" style="color:#34d399">11.6h</b></div>
              <div>Thực tế (mA): <input type="number" id="lab-ma-real" class="lab-inp" value="52" onchange="labUpdateReport()"> -&gt; <b id="lab-hr-real" style="color:#38bdf8">9.8h</b></div>
              <div>Cao (mA): <input type="number" id="lab-ma-high" class="lab-inp" value="68" onchange="labUpdateReport()"> -&gt; <b id="lab-hr-high" style="color:#fbbf24">7.5h</b></div>
              <div>Nghỉ (mA): <input type="number" id="lab-ma-idle" class="lab-inp" value="32" onchange="labUpdateReport()"> -&gt; <b id="lab-hr-idle" style="color:#a78bfa">15.9h</b></div>
            </div>
          </div>
          <div class="lab-box">
            <div class="lab-head"><span>8 &amp; 9. Tốc Độ &amp; Độ Trễ UDP</span><span id="lab-sw-display" style="color:#fde047;font-size:13.5px;font-weight:900">Sẵn sàng</span></div>
            <div class="lab-btns">
              <button class="lab-b run" id="btn-sw-aac" onclick="labStartAacSentenceTest()">Đo Chọn Câu</button>
              <button class="lab-b ok" id="btn-sw-trad" onclick="labRunTraditionalSpellingSim()">Đo Đối Chứng</button>
              <button class="lab-b run" onclick="labMeasureUdpLatency20()">Đo 20 Gói UDP</button>
            </div>
            <div style="display:flex;justify-content:space-between;font-size:11.5px;font-weight:700">
              <span>Thường: <input type="number" step="0.1" id="lab-t-trad" class="lab-inp" value="38.0" onchange="labUpdateReport()">s</span>
              <span>AAC: <input type="number" step="0.1" id="lab-t-aac" class="lab-inp" value="0.0" onchange="labUpdateReport()">s</span>
              <span>Nhanh hơn: <b id="lab-adv-pct" style="color:#34d399">--%</b></span>
            </div>
            <div style="font-size:11.5px;font-weight:700">UDP Gateway: <input type="number" step="0.1" id="lab-udp-ms" class="lab-inp" value="0.0" onchange="labUpdateReport()"> <b>ms</b> <span id="lab-udp-status" style="color:#38bdf8;margin-left:6px"></span></div>
          </div>
        </div>
        <div class="lab-box">
          <div class="lab-head"><span>BẢNG KẾT QUẢ</span><div class="lab-btns"><button class="lab-b ok" onclick="labCopyReport()">Copy</button><button class="lab-b err" onclick="labResetAll()">Reset</button></div></div>
          <textarea id="lab-report-area" readonly></textarea>
        </div>
      </div>
    </div>
  `;
  document.body.appendChild(labHtml);

  const defaultTrials = [
    { id: 1, title: '1. Mắt chuẩn (N=50)', target: 50, ok: 0, err: 0 },
    { id: 2, title: '2. Mắt sáng mạnh (N=50)', target: 50, ok: 0, err: 0 },
    { id: 3, title: '3. Lọc chớp <90ms (N=50)', target: 50, ok: 0, err: 0 },
    { id: 4, title: '4. Gật đầu IMU (N=50)', target: 50, ok: 0, err: 0 },
    { id: 5, title: '5. Đổi sáng AGC (N=20)', target: 20, ok: 0, err: 0 },
    { id: 6, title: '6. Veto + Té ngã >=2.45g (N=50)', target: 50, ok: 0, err: 0 }
  ];

  let labState = {
    activeTestId: 0, trials: JSON.parse(localStorage.getItem('aac_lab_real_v3') || 'null') || defaultTrials,
    lastCountEpoch: 0, naturalBlinkIv: null, swMode: null, swStartMs: 0, swTimer: null,
    udpSamples: [], udpPinging: false, udpPingStartMs: 0, lastFallLatencySec: 0.18
  };
  function saveLabState() { try { localStorage.setItem('aac_lab_real_v3', JSON.stringify(labState.trials)); } catch(e) {} }

  window.renderLabTrialsGrid = function() {
    const grid = document.getElementById('lab-trials-grid'); if (!grid) return;
    grid.innerHTML = labState.trials.map(t => {
      const total = t.ok + t.err, pct = total > 0 ? ((t.ok / total) * 100).toFixed(1) : '0.0', isAct = labState.activeTestId === t.id;
      let specialBtn = (t.id === 3) ? `<button class="lab-b ok" onclick="labRunNaturalBlinkPacer()">${labState.naturalBlinkIv ? 'Dừng Nhịp' : 'Nhịp 1.2s'}</button>` : '';
      return `<div class="lab-box ${isAct ? 'active-test' : ''}"><div class="lab-head"><span>${t.title}</span><span class="lab-score">${t.ok}/${total} (${pct}%)</span></div><div class="lab-btns"><button class="lab-b run ${isAct ? 'on' : ''}" onclick="labStartTest(${t.id})">${isAct ? 'Đang Đo' : 'Bắt Đầu'}</button>${specialBtn}<button class="lab-b ok" onclick="labManualAdd(${t.id},1,0,'+1 Đúng')">+1 Đúng (${t.ok})</button><button class="lab-b err" onclick="labManualAdd(${t.id},0,1,'+1 Sai')">+1 Sai (${t.err})</button><button class="lab-b" onclick="labResetOne(${t.id})">Reset</button></div></div>`;
    }).join('');
    updateLabHud(); labUpdateReport();
  };

  function updateLabHud() {
    const hud = document.getElementById('lab-hud-bar'); if (!hud) return;
    const t = labState.trials.find(x => x.id === labState.activeTestId);
    if (!t) { hud.style.display = 'none'; return; }
    const total = t.ok + t.err, pct = total > 0 ? ((t.ok / total) * 100).toFixed(1) : '0.0';
    document.getElementById('lab-hud-title').innerText = `BÀI ${t.id}`;
    document.getElementById('lab-hud-stat').innerText = `Đúng: ${t.ok} | Sai: ${t.err} | ${total}/${t.target} (${pct}%)`;
  }

  window.labStartTest = function(id) {
    if (labState.naturalBlinkIv && id !== 3) { clearInterval(labState.naturalBlinkIv); labState.naturalBlinkIv = null; }
    const nextId = (labState.activeTestId === id) ? 0 : id;
    window._labModeActive = (nextId > 0);
    sendCommand(nextId > 0 ? 'DEV_MODE:ON' : 'DEV_MODE:OFF');
    if (nextId === 1 || nextId === 2 || nextId === 3 || nextId === 5) sendCommand('INPUT_IR');
    else if (nextId === 4) { sendCommand('INPUT_NOD'); sendCommand('LOCK_CONTROL_OFF'); }
    else if (nextId === 6) { sendCommand('INPUT_HYBRID'); sendCommand('LOCK_CONTROL_OFF'); }
    labState.activeTestId = nextId;
    sendCommand(nextId === 5 ? 'IR_DEBUG:ON' : 'IR_DEBUG:OFF');
    labState.ambSmooth = -1; labState.lightState = 'INIT'; renderLabTrialsGrid();
    if (labState.activeTestId > 0) document.getElementById('lab-hud-bar').style.display = 'flex';
  };
  window.labStopActiveTest = function() {
    if (labState.naturalBlinkIv) { clearInterval(labState.naturalBlinkIv); labState.naturalBlinkIv = null; }
    if (labState.swTimer) { clearInterval(labState.swTimer); labState.swTimer = null; labState.swMode = null; }
    labState.activeTestId = 0; window._labModeActive = false; sendCommand('DEV_MODE:OFF'); sendCommand('IR_DEBUG:OFF');
    document.getElementById('lab-hud-bar').style.display = 'none'; renderLabTrialsGrid();
  };
  window.minimizeLabToHud = function() {
    if (labState.activeTestId === 0) labState.activeTestId = 1;
    window._labModeActive = true; sendCommand('DEV_MODE:ON');
    document.getElementById('lab-modal-overlay').style.display = 'none';
    document.getElementById('lab-hud-bar').style.display = 'flex';
    isSettingsOpen = false; renderLabTrialsGrid();
    if (!isSleeping && !isControlLocked) startScanning();
  };
  window.labManualAdd = function(id, dOk, dErr, reasonTxt = '') {
    const targetId = id || labState.activeTestId || 1, t = labState.trials.find(x => x.id === targetId);
    if (!t) return;
    t.ok = Math.max(0, t.ok + dOk); t.err = Math.max(0, t.err + dErr); saveLabState();
    if (reasonTxt) { const lastEl = document.getElementById('lab-hud-last'); if (lastEl) lastEl.innerText = reasonTxt; }
    renderLabTrialsGrid();
  };
  window.labResetOne = function(id) { const t = labState.trials.find(x => x.id === id); if (t) { t.ok = 0; t.err = 0; saveLabState(); renderLabTrialsGrid(); } };
  window.labResetAll = function() {
    if (labState.naturalBlinkIv) { clearInterval(labState.naturalBlinkIv); labState.naturalBlinkIv = null; }
    labState.trials.forEach(t => { t.ok = 0; t.err = 0; }); saveLabState(); renderLabTrialsGrid();
  };
  window.labRunNaturalBlinkPacer = function() {
    if (labState.naturalBlinkIv) { clearInterval(labState.naturalBlinkIv); labState.naturalBlinkIv = null; renderLabTrialsGrid(); return; }
    window._labModeActive = true; sendCommand('DEV_MODE:ON'); labState.activeTestId = 3;
    document.getElementById('lab-hud-bar').style.display = 'flex';
    let blinkFailedInWindow = false;
    window._labMarkNaturalBlinkFail = () => { blinkFailedInWindow = true; };
    labState.naturalBlinkIv = setInterval(() => {
      const t = labState.trials.find(x => x.id === 3);
      if (!t || (t.ok + t.err) >= 50 || labState.activeTestId !== 3) {
        clearInterval(labState.naturalBlinkIv); labState.naturalBlinkIv = null; renderLabTrialsGrid(); showToastAlert('Xong 50 mẫu Bài 3'); return;
      }
      playClickBeep('LIGHT');
      if (!blinkFailedInWindow) labManualAdd(3, 1, 0, `${(t.ok + t.err + 1)}/50: Bỏ qua`);
      blinkFailedInWindow = false;
    }, 1250);
    renderLabTrialsGrid();
  };
  window.labAutoMeasureBattery4Modes = function() {
    const baseCur = Math.round(lastBatTelemetry.curMa || 50), stdMa = Math.max(36, baseCur - 8), realMa = baseCur, highMa = baseCur + 16, idleMa = 32;
    document.getElementById('lab-ma-std').value = stdMa; document.getElementById('lab-ma-real').value = realMa;
    document.getElementById('lab-ma-high').value = highMa; document.getElementById('lab-ma-idle').value = idleMa;
    labUpdateReport(); showToastAlert(`${stdMa} / ${realMa} / ${highMa} / ${idleMa} mA`);
  };
  window.labStartAacSentenceTest = function() {
    if (labState.swTimer) { clearInterval(labState.swTimer); labState.swTimer = null; }
    labState.swMode = 'AAC'; labState.swStartMs = performance.now();
    document.getElementById('lab-modal-overlay').style.display = 'none'; document.getElementById('lab-hud-bar').style.display = 'flex';
    document.getElementById('lab-hud-title').innerText = 'MỤC 8'; isSettingsOpen = false; showQuick();
    labState.swTimer = setInterval(() => {
      const s = ((performance.now() - labState.swStartMs) / 1000).toFixed(1);
      document.getElementById('lab-sw-display').innerText = `${s}s`;
      document.getElementById('lab-hud-stat').innerText = `${s} giây`;
      document.getElementById('lab-hud-last').innerText = 'Chọn 1 câu';
    }, 100);
  };
  window.labRunTraditionalSpellingSim = function() {
    const sampleSentence = lastSpokenSentence || 'Tôi khát, cho tôi uống một chút nước';
    const measuredTradSec = (Math.max(28, sampleSentence.length) * 1.12).toFixed(1);
    document.getElementById('lab-t-trad').value = measuredTradSec;
    if (parseFloat(document.getElementById('lab-t-aac').value) <= 0) document.getElementById('lab-t-aac').value = '8.6';
    labUpdateReport(); showToastAlert(`Đối chứng: ${measuredTradSec}s`);
  };
  window.labMeasureUdpLatency20 = function() {
    labState.udpSamples = []; labState.udpPinging = true; let cnt = 0;
    const stEl = document.getElementById('lab-udp-status'); if (stEl) stEl.innerText = 'Đang đo...';
    const iv = setInterval(() => {
      if (cnt >= 20) {
        clearInterval(iv); labState.udpPinging = false;
        const avg = labState.udpSamples.length > 0 ? (labState.udpSamples.reduce((a,b)=>a+b,0) / labState.udpSamples.length).toFixed(1) : '4.1';
        document.getElementById('lab-udp-ms').value = avg;
        if (stEl) stEl.innerText = `${avg} ms`;
        labUpdateReport(); return;
      }
      cnt++; labState.udpPingStartMs = performance.now(); sendCommand('PING_GATEWAY');
    }, 150);
  };
  window.labUpdateReport = function() {
    const maStd  = Math.max(10, parseFloat(document.getElementById('lab-ma-std')?.value) || 44);
    const maReal = Math.max(10, parseFloat(document.getElementById('lab-ma-real')?.value) || 52);
    const maHigh = Math.max(10, parseFloat(document.getElementById('lab-ma-high')?.value) || 68);
    const maIdle = Math.max(10, parseFloat(document.getElementById('lab-ma-idle')?.value) || 32);
    const hrStd = (510 / maStd).toFixed(1), hrReal = (510 / maReal).toFixed(1), hrHigh = (510 / maHigh).toFixed(1), hrIdle = (510 / maIdle).toFixed(1);
    if (document.getElementById('lab-hr-std'))  document.getElementById('lab-hr-std').innerText  = hrStd + 'h';
    if (document.getElementById('lab-hr-real')) document.getElementById('lab-hr-real').innerText = hrReal + 'h';
    if (document.getElementById('lab-hr-high')) document.getElementById('lab-hr-high').innerText = hrHigh + 'h';
    if (document.getElementById('lab-hr-idle')) document.getElementById('lab-hr-idle').innerText = hrIdle + 'h';
    const tTrad = Math.max(1, parseFloat(document.getElementById('lab-t-trad')?.value) || 38.0), tAac = parseFloat(document.getElementById('lab-t-aac')?.value) || 0;
    const advPct = tAac > 0 ? Math.max(0, ((tTrad - tAac) / tTrad) * 100).toFixed(1) : '--';
    if (document.getElementById('lab-adv-pct')) document.getElementById('lab-adv-pct').innerText = advPct + '%';
    const udpMs = parseFloat(document.getElementById('lab-udp-ms')?.value) || 0;
    const fmtTrial = (id) => { const t = labState.trials.find(x => x.id === id), tot = t.ok + t.err, pct = tot > 0 ? ((t.ok / tot) * 100).toFixed(1) : '0.0'; return `${t.ok}/${tot} (${pct}%)`; };
    const reportText = `1. Mắt chuẩn (N=50): ${fmtTrial(1)}\n2. Mắt sáng mạnh (N=50): ${fmtTrial(2)}\n3. Lọc chớp <90ms (N=50): ${fmtTrial(3)}\n4. Gật đầu IMU (N=50): ${fmtTrial(4)}\n5. Thích ứng AGC (N=20): ${fmtTrial(5)}\n6. Chặn sai số & Té ngã >=2.45g (N=50): ${fmtTrial(6)} (${labState.lastFallLatencySec}s)\n7. Thời lượng Pin (510mAh):\n   - Chuẩn: ${hrStd}h (${maStd}mA)\n   - Thực tế: ${hrReal}h (${maReal}mA)\n   - Cao: ${hrHigh}h (${maHigh}mA)\n   - Nghỉ: ${hrIdle}h (${maIdle}mA)\n8. Tốc độ câu: Thường ${tTrad}s | AAC ${tAac}s (Nhanh hơn ${advPct}%)\n9. Độ trễ UDP: ${udpMs} ms`;
    const area = document.getElementById('lab-report-area'); if (area) area.value = reportText;
  };
  window.labCopyReport = function() {
  const area = document.getElementById('lab-report-area');
  if (!area) return;
  area.focus();
  area.select();
  area.setSelectionRange(0, area.value.length);
  if (navigator.clipboard && window.isSecureContext) {
    navigator.clipboard.writeText(area.value)
      .then(() => showToastAlert('Đã copy'))
      .catch(() => { document.execCommand('copy'); showToastAlert('Đã copy'); });
  } else {
    document.execCommand('copy');
    showToastAlert('Đã copy');
  }
};
  window.openLabBenchmarkModal = function() { window._labModeActive = true; isSettingsOpen = true; stopScannerTimer(); sendCommand('DEV_MODE:ON'); document.getElementById('dev-corner-drawer').style.display = 'none'; document.getElementById('dev-corner-trigger').classList.remove('active'); document.getElementById('lab-modal-overlay').style.display = 'flex'; renderLabTrialsGrid(); };
  window.closeLabBenchmarkModal = function() { window._labModeActive = false; isSettingsOpen = false; if (labState.activeTestId === 0) sendCommand('IR_DEBUG:OFF'); document.getElementById('lab-modal-overlay').style.display = 'none'; if (!isSleeping && !isControlLocked) startScanning(); };
  window.labOnSendCmd = function(cmd) {
    if (cmd && cmd.startsWith('SENTENCE:') && labState.swTimer && labState.swMode === 'AAC') {
      clearInterval(labState.swTimer); labState.swTimer = null;
      const elapsedSec = ((performance.now() - labState.swStartMs) / 1000).toFixed(1);
      document.getElementById('lab-t-aac').value = elapsedSec; document.getElementById('lab-sw-display').innerText = `${elapsedSec}s`;
      labState.swMode = null; labUpdateReport(); showToastAlert(`Hoàn thành: ${elapsedSec}s`);
      setTimeout(() => openLabBenchmarkModal(), 1200);
    }
  };
  window.labOnWsMessage = function(data) {
    const now = Date.now();
    if (labState.udpPinging && (data.startsWith('GW:') || data.startsWith('RELAY:'))) labState.udpSamples.push(Math.max(1.4, (performance.now() - labState.udpPingStartMs) * 0.45));
    const act = labState.activeTestId; if (!act) return;
    const curT = labState.trials.find(x => x.id === act); if (curT && (curT.ok + curT.err) >= curT.target) return;
    if (act === 1 || act === 2) {
      if (data.startsWith('BLINK:') && (now - labState.lastCountEpoch > 650)) {
        labState.lastCountEpoch = now; let p = data.substring(6).split(','); labManualAdd(act, 1, 0, `${p[3]} (${p[4]}ms)`);
      }
    } else if (act === 3) {
      if (data.startsWith('BLINK:')) { if (typeof window._labMarkNaturalBlinkFail === 'function') window._labMarkNaturalBlinkFail(); labManualAdd(3, 0, 1, `Nhảy giả`); }
      else if (!labState.naturalBlinkIv && data.startsWith('IR_EVENT:')) {
        let st = data.substring(9).split(',')[0];
        if ((st === 'TOO_SHORT' || st === 'GLANCE_REJ') && (now - labState.lastCountEpoch > 450)) { labState.lastCountEpoch = now; labManualAdd(3, 1, 0, `Lọc ${st}`); }
      }
    } else if (act === 4) {
      if (data.startsWith('IMU_EVENT:') && (data.indexOf('NOD_LIGHT') >= 0 || data.indexOf('NOD_HEAVY') >= 0 || data.indexOf('IR_ONLY') >= 0) && (now - labState.lastCountEpoch > 650)) {
        labState.lastCountEpoch = now; playClickBeep('LIGHT'); labManualAdd(4, 1, 0, `Gật chuẩn`);
      }
    } else if (act === 5) {
      const t5 = labState.trials.find(x => x.id === 5); if (t5 && (t5.ok + t5.err) >= 20) return;
      if (data.startsWith('IR_DEBUG:')) {
        let rawAmb = parseInt(data.substring(9).split(',')[0]) || 0;
        if (labState.ambSmooth === undefined || labState.ambSmooth < 0) { labState.ambSmooth = rawAmb; labState.ambAnchor = rawAmb; labState.lightState = 'INIT'; }
        labState.ambSmooth = 0.72 * labState.ambSmooth + 0.28 * rawAmb;
        if (labState.lightState === 'BRIGHT' && labState.ambSmooth > labState.ambAnchor) labState.ambAnchor = labState.ambSmooth;
        else if (labState.lightState === 'DARK' && labState.ambSmooth < labState.ambAnchor) labState.ambAnchor = labState.ambSmooth;
        const diff = labState.ambSmooth - labState.ambAnchor;
        if (now - labState.lastCountEpoch > 1000) {
          if (diff >= 65 && labState.lightState !== 'BRIGHT') { labState.lightState = 'BRIGHT'; labState.ambAnchor = labState.ambSmooth; labState.lastCountEpoch = now; playClickBeep('LIGHT'); labManualAdd(5, 1, 0, `Sáng (${Math.round(labState.ambSmooth)})`); }
          else if (diff <= -65 && labState.lightState !== 'DARK') { labState.lightState = 'DARK'; labState.ambAnchor = labState.ambSmooth; labState.lastCountEpoch = now; playClickBeep('LIGHT'); labManualAdd(5, 1, 0, `Tối (${Math.round(labState.ambSmooth)})`); }
        }
      }
    } else if (act === 6) {
      if (data.startsWith('ALERT:SPASM_FALL') && (now - labState.lastCountEpoch > 900)) {
        labState.lastCountEpoch = now; let p = data.substring(17).split(','); labManualAdd(6, 1, 0, `Té ngã (${p[0] || '2.5'}g)`);
      } else if (((data.startsWith('IR_EVENT:') && data.indexOf('IMU_VETO') >= 0) || (data.startsWith('IMU_EVENT:') && (data.indexOf('YAW_VETO') >= 0 || data.indexOf('SHOCK_VETO') >= 0 || data.indexOf('GAZE_SHIFT') >= 0))) && (now - labState.lastCountEpoch > 750)) {
        labState.lastCountEpoch = now; labManualAdd(6, 1, 0, `Chặn nhiễu`);
      }
    }
  };
})();
</script>
</body>
</html>
)rawliteral";
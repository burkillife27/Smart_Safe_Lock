#ifndef WEB_UI_H
#define WEB_UI_H

#include <Arduino.h>

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="tr">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no, viewport-fit=cover">
  <meta name="theme-color" content="#070b14">
  <meta name="mobile-web-app-capable" content="yes">
  <meta name="apple-mobile-web-app-capable" content="yes">
  <meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
  <meta name="apple-mobile-web-app-title" content="Kasa Kontrol">
  <link rel="manifest" href="/manifest.webmanifest">
  <link rel="icon" type="image/svg+xml" href="/icon.svg">
  <link rel="icon" type="image/png" sizes="192x192" href="/icon-192.png">
  <link rel="apple-touch-icon" sizes="192x192" href="/icon-192.png">
  <title>Kasa Kontrol — ESP-32 Güvenlik Paneli</title>
  <style>
    :root {
      --bg: #070b14;
      --bg-grad-1: rgba(16, 185, 129, 0.08);
      --bg-grad-2: rgba(56, 189, 248, 0.07);
      --card: rgba(15, 23, 42, 0.78);
      --card-solid: #0f172a;
      --border: rgba(148, 163, 184, 0.14);
      --text: #f1f5f9;
      --muted: #94a3b8;
      --dim: #64748b;
      --ok: #10b981;
      --ok-soft: rgba(16, 185, 129, 0.15);
      --warn: #f59e0b;
      --warn-soft: rgba(245, 158, 11, 0.15);
      --danger: #f43f5e;
      --danger-soft: rgba(244, 63, 94, 0.16);
      --accent: #38bdf8;
      --accent-soft: rgba(56, 189, 248, 0.14);
      --radius: 18px;
      --shadow: 0 12px 32px rgba(0, 0, 0, 0.35);
    }

    * { box-sizing: border-box; margin: 0; padding: 0; }

    body {
      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, Inter, Arial, sans-serif;
      background-color: var(--bg);
      background-image:
        radial-gradient(circle at 12% 8%, var(--bg-grad-1), transparent 36%),
        radial-gradient(circle at 88% 12%, var(--bg-grad-2), transparent 38%),
        linear-gradient(180deg, #060911 0%, #09101d 100%);
      color: var(--text);
      min-height: 100vh;
      line-height: 1.45;
      -webkit-font-smoothing: antialiased;
    }

    .container {
      max-width: 1120px;
      margin: 0 auto;
      padding: calc(18px + env(safe-area-inset-top)) calc(16px + env(safe-area-inset-right)) calc(40px + env(safe-area-inset-bottom)) calc(16px + env(safe-area-inset-left));
    }

    /* Header */
    .topbar {
      display: flex;
      align-items: center;
      justify-content: space-between;
      gap: 12px;
      padding: 6px 2px 18px;
      flex-wrap: wrap;
    }

    .brand {
      display: flex;
      align-items: center;
      gap: 12px;
    }

    .brand-icon {
      width: 44px;
      height: 44px;
      border-radius: 14px;
      display: grid;
      place-items: center;
      background: linear-gradient(135deg, rgba(16, 185, 129, 0.22), rgba(56, 189, 248, 0.18));
      border: 1px solid rgba(56, 189, 248, 0.3);
      color: var(--accent);
      box-shadow: 0 0 24px rgba(56, 189, 248, 0.15);
    }

    .brand h1 {
      font-size: 1.15rem;
      font-weight: 700;
      letter-spacing: 0.04em;
    }

    .brand p {
      font-size: 0.78rem;
      color: var(--muted);
    }

    .topbar-right {
      display: flex;
      align-items: center;
      gap: 8px;
      flex-wrap: wrap;
    }

    .pill {
      display: inline-flex;
      align-items: center;
      gap: 7px;
      padding: 6px 12px;
      border-radius: 999px;
      font-size: 0.74rem;
      font-weight: 600;
      letter-spacing: 0.03em;
      background: var(--card);
      border: 1px solid var(--border);
      color: var(--muted);
    }

    .dot {
      width: 8px;
      height: 8px;
      border-radius: 50%;
      background: var(--dim);
    }

    .pill.live { color: var(--ok); border-color: rgba(16, 185, 129, 0.35); background: var(--ok-soft); }
    .pill.live .dot { background: var(--ok); box-shadow: 0 0 10px var(--ok); animation: pulse 1.8s infinite; }
    .pill.demo { color: var(--warn); border-color: rgba(245, 158, 11, 0.35); background: var(--warn-soft); }
    .pill.demo .dot { background: var(--warn); }
    .pill.offline { color: var(--danger); border-color: rgba(244, 63, 94, 0.35); background: var(--danger-soft); }
    .pill.offline .dot { background: var(--danger); }

    @keyframes pulse {
      0%, 100% { opacity: 1; transform: scale(1); }
      50% { opacity: 0.5; transform: scale(0.85); }
    }

    /* Hero Banner */
    .hero {
      position: relative;
      overflow: hidden;
      background: var(--card);
      border: 1px solid var(--border);
      border-radius: 22px;
      padding: 20px 22px;
      margin-bottom: 16px;
      display: flex;
      align-items: center;
      justify-content: space-between;
      gap: 16px;
      backdrop-filter: blur(12px);
      box-shadow: var(--shadow);
      transition: border-color 0.3s ease, background 0.3s ease;
    }

    .hero.state-ok { border-color: rgba(16, 185, 129, 0.35); }
    .hero.state-alert {
      border-color: rgba(244, 63, 94, 0.65);
      background: linear-gradient(90deg, rgba(244, 63, 94, 0.16), rgba(15, 23, 42, 0.85));
      animation: alertBorder 1.2s infinite;
    }
    .hero.state-locked {
      border-color: rgba(245, 158, 11, 0.45);
      background: linear-gradient(90deg, rgba(245, 158, 11, 0.11), rgba(15, 23, 42, 0.85));
    }
    .hero.state-off { border-color: rgba(148, 163, 184, 0.2); }

    @keyframes alertBorder {
      0%, 100% { box-shadow: 0 0 0 0 rgba(244, 63, 94, 0.3), var(--shadow); }
      50% { box-shadow: 0 0 28px 0 rgba(244, 63, 94, 0.35), var(--shadow); }
    }

    .hero-left {
      display: flex;
      align-items: center;
      gap: 16px;
    }

    .hero-badge {
      width: 54px;
      height: 54px;
      border-radius: 16px;
      display: grid;
      place-items: center;
      flex-shrink: 0;
      background: var(--ok-soft);
      color: var(--ok);
      border: 1px solid rgba(16, 185, 129, 0.35);
      transition: all 0.25s ease;
    }

    .hero.state-alert .hero-badge { background: var(--danger-soft); color: var(--danger); border-color: rgba(244, 63, 94, 0.5); }
    .hero.state-locked .hero-badge { background: var(--warn-soft); color: var(--warn); border-color: rgba(245, 158, 11, 0.45); }
    .hero.state-off .hero-badge { background: rgba(100, 116, 139, 0.18); color: var(--muted); border-color: var(--border); }

    .hero-title {
      font-size: 1.3rem;
      font-weight: 700;
      letter-spacing: -0.01em;
    }

    .hero-sub {
      font-size: 0.85rem;
      color: var(--muted);
      margin-top: 2px;
    }

    .hero-meta {
      text-align: right;
      font-size: 0.78rem;
      color: var(--muted);
      flex-shrink: 0;
    }

    .hero-meta strong {
      display: block;
      color: var(--text);
      font-size: 0.95rem;
      font-variant-numeric: tabular-nums;
    }

    /* Grid */
    .grid-3 {
      display: grid;
      grid-template-columns: repeat(3, minmax(0, 1fr));
      gap: 16px;
      margin-bottom: 16px;
    }

    .grid-2 {
      display: grid;
      grid-template-columns: 1.25fr 1fr;
      gap: 16px;
      margin-bottom: 16px;
    }

    .card {
      background: var(--card);
      border: 1px solid var(--border);
      border-radius: var(--radius);
      padding: 18px;
      backdrop-filter: blur(12px);
      box-shadow: var(--shadow);
      display: flex;
      flex-direction: column;
      gap: 12px;
    }

    .card-header {
      display: flex;
      align-items: center;
      justify-content: space-between;
      gap: 10px;
    }

    .card-title {
      display: flex;
      align-items: center;
      gap: 8px;
      font-size: 0.82rem;
      font-weight: 600;
      text-transform: uppercase;
      letter-spacing: 0.06em;
      color: var(--muted);
    }

    .tag {
      font-size: 0.7rem;
      font-weight: 700;
      padding: 4px 9px;
      border-radius: 999px;
      letter-spacing: 0.03em;
      background: rgba(148, 163, 184, 0.14);
      color: var(--muted);
    }
    .tag.ok { background: var(--ok-soft); color: var(--ok); }
    .tag.warn { background: var(--warn-soft); color: var(--warn); }
    .tag.danger { background: var(--danger-soft); color: var(--danger); }
    .tag.accent { background: var(--accent-soft); color: var(--accent); }

    /* Door Status Card */
    .status-main {
      display: flex;
      align-items: center;
      gap: 14px;
      margin-top: 2px;
    }

    .status-circle {
      width: 58px;
      height: 58px;
      border-radius: 18px;
      display: grid;
      place-items: center;
      flex-shrink: 0;
      background: var(--ok-soft);
      color: var(--ok);
      border: 1px solid rgba(16, 185, 129, 0.35);
      transition: all 0.25s ease;
    }

    .status-circle.open {
      background: var(--danger-soft);
      color: var(--danger);
      border-color: rgba(244, 63, 94, 0.45);
    }

    .big-value {
      font-size: 1.75rem;
      font-weight: 800;
      letter-spacing: -0.02em;
      line-height: 1.1;
      font-variant-numeric: tabular-nums;
    }

    .big-value span {
      font-size: 0.95rem;
      font-weight: 600;
      color: var(--muted);
      margin-left: 4px;
    }

    .hint {
      font-size: 0.78rem;
      color: var(--dim);
      margin-top: auto;
    }

    /* Switch */
    .switch-row {
      display: flex;
      align-items: center;
      justify-content: space-between;
      gap: 12px;
    }

    .switch {
      position: relative;
      display: inline-block;
      width: 60px;
      height: 34px;
      flex-shrink: 0;
    }

    .switch input { opacity: 0; width: 0; height: 0; }

    .slider {
      position: absolute;
      cursor: pointer;
      inset: 0;
      background: #1e293b;
      border: 1px solid rgba(148, 163, 184, 0.25);
      transition: 0.25s;
      border-radius: 999px;
    }

    .slider::before {
      position: absolute;
      content: "";
      height: 26px;
      width: 26px;
      left: 3px;
      top: 3px;
      background: #e2e8f0;
      transition: 0.25s;
      border-radius: 50%;
      box-shadow: 0 2px 6px rgba(0, 0, 0, 0.35);
    }

    .switch input:checked + .slider {
      background: linear-gradient(135deg, #d97706, #f59e0b);
      border-color: rgba(245, 158, 11, 0.7);
      box-shadow: 0 0 18px rgba(245, 158, 11, 0.35);
    }

    .switch.green input:checked + .slider {
      background: linear-gradient(135deg, #059669, #10b981);
      border-color: rgba(16, 185, 129, 0.7);
      box-shadow: 0 0 18px rgba(16, 185, 129, 0.3);
    }

    .switch input:checked + .slider::before {
      transform: translateX(26px);
      background: #fff;
    }

    .switch.sm { width: 48px; height: 28px; }
    .switch.sm .slider::before { height: 20px; width: 20px; }
    .switch.sm input:checked + .slider::before { transform: translateX(20px); }

    /* Proximity bar */
    .meter-wrap {
      display: flex;
      flex-direction: column;
      gap: 6px;
      margin-top: 2px;
    }

    .meter-track {
      position: relative;
      height: 12px;
      border-radius: 999px;
      background: #1e293b;
      overflow: hidden;
      border: 1px solid var(--border);
    }

    .meter-fill {
      height: 100%;
      width: 0%;
      border-radius: 999px;
      background: linear-gradient(90deg, var(--ok), #34d399);
      transition: width 0.25s ease, background 0.25s ease;
    }

    .meter-marker {
      position: absolute;
      top: -2px;
      bottom: -2px;
      width: 2px;
      background: #fff;
      box-shadow: 0 0 6px rgba(255, 255, 255, 0.9);
      left: 25%;
    }

    .meter-labels {
      display: flex;
      justify-content: space-between;
      font-size: 0.72rem;
      color: var(--dim);
      font-variant-numeric: tabular-nums;
    }

    /* Chart */
    .chart-box {
      position: relative;
      width: 100%;
      height: 225px;
      border-radius: 14px;
      background: rgba(7, 11, 20, 0.6);
      border: 1px solid rgba(148, 163, 184, 0.1);
      overflow: hidden;
    }

    #distanceChart {
      width: 100%;
      height: 100%;
      display: block;
    }

    /* Controls */
    .control-group {
      display: flex;
      flex-direction: column;
      gap: 8px;
      padding-bottom: 12px;
      border-bottom: 1px solid rgba(148, 163, 184, 0.1);
    }

    .control-group:last-child {
      padding-bottom: 0;
      border-bottom: none;
    }

    .control-label {
      display: flex;
      align-items: center;
      justify-content: space-between;
      font-size: 0.86rem;
      font-weight: 600;
    }

    .range-row {
      display: flex;
      align-items: center;
      gap: 10px;
    }

    input[type="range"] {
      flex: 1;
      accent-color: var(--accent);
      cursor: pointer;
    }

    input[type="number"],
    input[type="text"],
    input[type="password"] {
      background: rgba(7, 11, 20, 0.75);
      border: 1px solid rgba(148, 163, 184, 0.22);
      color: var(--text);
      border-radius: 10px;
      padding: 8px 11px;
      font-size: 0.88rem;
      outline: none;
      transition: border-color 0.2s;
    }

    input[type="number"] { width: 78px; text-align: center; font-variant-numeric: tabular-nums; }
    input[type="text"] { width: 100%; }

    input:focus { border-color: var(--accent); }

    .btn-row {
      display: flex;
      gap: 8px;
      flex-wrap: wrap;
    }

    button {
      border: none;
      cursor: pointer;
      border-radius: 10px;
      padding: 9px 14px;
      font-size: 0.82rem;
      font-weight: 600;
      transition: transform 0.1s ease, opacity 0.2s ease, background 0.2s ease;
    }

    button:active { transform: scale(0.97); }

    .btn-primary {
      background: linear-gradient(135deg, #0284c7, #38bdf8);
      color: #061221;
    }

    .btn-secondary {
      background: rgba(148, 163, 184, 0.14);
      color: var(--text);
      border: 1px solid var(--border);
    }

    .btn-danger-soft {
      background: var(--danger-soft);
      color: var(--danger);
      border: 1px solid rgba(244, 63, 94, 0.28);
      padding: 6px 11px;
      font-size: 0.75rem;
    }

    /* Logs */
    .log-list {
      max-height: 220px;
      overflow-y: auto;
      display: flex;
      flex-direction: column;
      gap: 8px;
      padding-right: 4px;
    }

    .log-item {
      display: flex;
      align-items: center;
      justify-content: space-between;
      gap: 12px;
      padding: 9px 12px;
      border-radius: 12px;
      background: rgba(7, 11, 20, 0.55);
      border: 1px solid rgba(148, 163, 184, 0.1);
      font-size: 0.82rem;
    }

    .log-left {
      display: flex;
      align-items: center;
      gap: 10px;
      min-width: 0;
    }

    .log-dot {
      width: 8px;
      height: 8px;
      border-radius: 50%;
      flex-shrink: 0;
    }
    .log-dot.alarm { background: var(--danger); box-shadow: 0 0 8px var(--danger); }
    .log-dot.warn { background: var(--warn); }
    .log-dot.info { background: var(--accent); }
    .log-dot.ok { background: var(--ok); }

    .log-msg {
      color: var(--text);
      word-break: break-word;
    }

    .log-time {
      color: var(--dim);
      font-size: 0.73rem;
      white-space: nowrap;
      font-variant-numeric: tabular-nums;
    }

    /* Toast */
    .toast {
      position: fixed;
      bottom: 20px;
      left: 50%;
      transform: translateX(-50%) translateY(20px);
      background: #111c33;
      color: var(--text);
      border: 1px solid rgba(56, 189, 248, 0.4);
      padding: 10px 18px;
      border-radius: 999px;
      font-size: 0.82rem;
      font-weight: 600;
      box-shadow: 0 10px 30px rgba(0, 0, 0, 0.5);
      opacity: 0;
      pointer-events: none;
      transition: all 0.25s ease;
      z-index: 50;
    }

    .toast.show { opacity: 1; transform: translateX(-50%) translateY(0); }

    /* Auth Modal */
    .modal-backdrop {
      position: fixed;
      inset: 0;
      background: rgba(2, 6, 15, 0.86);
      backdrop-filter: blur(8px);
      display: none;
      place-items: center;
      padding: 16px;
      z-index: 100;
    }

    .modal-backdrop.open { display: grid; }

    .modal {
      width: 100%;
      max-width: 360px;
      background: var(--card-solid);
      border: 1px solid rgba(56, 189, 248, 0.35);
      border-radius: 20px;
      padding: 22px;
      box-shadow: var(--shadow);
      display: flex;
      flex-direction: column;
      gap: 12px;
    }

    .demo-bar {
      display: none;
      align-items: center;
      justify-content: space-between;
      gap: 10px;
      flex-wrap: wrap;
      margin-bottom: 14px;
      padding: 10px 14px;
      border-radius: 14px;
      background: rgba(245, 158, 11, 0.1);
      border: 1px dashed rgba(245, 158, 11, 0.4);
      font-size: 0.78rem;
      color: #fde68a;
    }

    .demo-bar.visible { display: flex; }

    /* Responsive */
    @media (max-width: 900px) {
      .grid-3 { grid-template-columns: 1fr; }
      .grid-2 { grid-template-columns: 1fr; }
      .hero { flex-direction: column; align-items: flex-start; }
      .hero-meta { text-align: left; }
    }

    @media (max-width: 480px) {
      .container { padding: 12px 12px 32px; }
      .hero-title { font-size: 1.1rem; }
      .big-value { font-size: 1.55rem; }
    }
    /* DIP Switch Grid */
    .dip-grid {
      display: grid;
      grid-template-columns: repeat(8, 1fr);
      gap: 6px;
      margin: 8px 0 10px;
    }
    .dip-btn {
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
      gap: 4px;
      padding: 8px 2px;
      border-radius: 10px;
      border: 1px solid var(--border);
      background: rgba(15, 23, 42, 0.9);
      color: var(--muted);
      font-size: 0.68rem;
      font-weight: 700;
      cursor: pointer;
      transition: all 0.15s ease;
    }
    .dip-btn .dip-num {
      font-size: 0.65rem;
      color: var(--dim);
    }
    .dip-btn .dip-bar {
      width: 16px;
      height: 22px;
      border-radius: 5px;
      background: rgba(148, 163, 184, 0.14);
      position: relative;
      border: 1px solid rgba(148, 163, 184, 0.18);
    }
    .dip-btn .dip-bar::after {
      content: "";
      position: absolute;
      left: 2px;
      right: 2px;
      bottom: 2px;
      height: 9px;
      border-radius: 3px;
      background: #64748b;
      transition: all 0.15s ease;
    }
    .dip-btn.on {
      border-color: rgba(16, 185, 129, 0.45);
      background: rgba(16, 185, 129, 0.12);
      color: var(--ok);
    }
    .dip-btn.on .dip-bar::after {
      bottom: auto;
      top: 2px;
      background: var(--ok);
    }
    @media (max-width: 520px) {
      .dip-grid { gap: 4px; }
      .dip-btn { padding: 6px 1px; font-size: 0.62rem; }
    }
    .install-btn {
      display: inline-flex;
      align-items: center;
      gap: 6px;
      padding: 6px 12px;
      border-radius: 999px;
      font-size: 0.74rem;
      font-weight: 600;
      letter-spacing: 0.02em;
      cursor: pointer;
      background: var(--accent-soft);
      border: 1px solid rgba(56, 189, 248, 0.35);
      color: var(--accent);
      transition: background 0.15s ease, transform 0.15s ease;
    }
    .install-btn:hover { background: rgba(56, 189, 248, 0.22); }
    .install-btn:active { transform: scale(0.97); }
    .install-btn.hidden { display: none; }
    .install-steps {
      display: grid;
      gap: 8px;
      font-size: 0.8rem;
      color: var(--muted);
      line-height: 1.5;
    }
    .install-step {
      background: rgba(2, 6, 23, 0.45);
      border: 1px solid var(--border);
      border-radius: 12px;
      padding: 9px 11px;
    }
    .install-step strong { color: var(--text); }
  </style>
</head>
<body>
  <div class="container">
    <!-- Header -->
    <header class="topbar">
      <div class="brand">
        <div class="brand-icon" aria-hidden="true">
          <svg width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
            <path d="M12 22s8-4 8-10V5l-8-3-8 3v7c0 6 8 10 8 10z"/>
            <circle cx="12" cy="11" r="2.2"/>
            <path d="M12 13.2V16"/>
          </svg>
        </div>
        <div>
          <h1>KASA KONTROL</h1>
          <p>ESP-32 Akıllı Güvenlik Paneli</p>
        </div>
      </div>

      <div class="topbar-right">
        <button type="button" class="install-btn" id="installBtn" title="Telefona uygulama olarak ekle">
          <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true">
            <path d="M12 3v12"/>
            <path d="M7 10l5 5 5-5"/>
            <path d="M5 21h14"/>
          </svg>
          <span>Uygulama Yükle</span>
        </button>
        <span class="pill" id="wifiPill">Wi-Fi: --</span>
        <span class="pill demo" id="connPill"><span class="dot"></span><span id="connText">BAĞLANIYOR</span></span>
      </div>
    </header>

    <!-- Demo bar (only shown when previewed without ESP32) -->
    <div class="demo-bar" id="demoBar">
      <span><strong>Önizleme Modu:</strong> ESP-32 bağlantısı olmadığı için simüle edilmiş veriler gösteriliyor.</span>
      <button class="btn-secondary" id="demoToggleDoor" style="padding:5px 10px;font-size:0.74rem;">Demo: Kasa Kapısını Aç/Kapat</button>
    </div>

    <!-- Hero Status Banner -->
    <section class="hero state-ok" id="heroBanner">
      <div class="hero-left">
        <div class="hero-badge" id="heroBadge">
          <svg id="heroIcon" width="26" height="26" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round">
            <path d="M20 6L9 17l-5-5"/>
          </svg>
        </div>
        <div>
          <div class="hero-title" id="heroTitle">Kasa Güvende</div>
          <div class="hero-sub" id="heroSub">Yakınlık sensörü aktif. Eşik değerin altında cisim algılanmadı.</div>
        </div>
      </div>
      <div class="hero-meta">
        <span>Son güncelleme</span>
        <strong id="lastUpdate">--:--:--</strong>
      </div>
    </section>

    <!-- Top Cards -->
    <section class="grid-3">
      <!-- Kasa Durumu -->
      <article class="card">
        <div class="card-header">
          <div class="card-title">
            <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="3" y="11" width="18" height="11" rx="2"/><path d="M7 11V7a5 5 0 0 1 10 0v4"/></svg>
            Kasa Durumu
          </div>
          <span class="tag ok" id="doorTag">KİLİTLİ</span>
        </div>

        <div class="status-main">
          <div class="status-circle" id="doorCircle">
            <svg id="doorSvg" width="28" height="28" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round">
              <rect x="4" y="11" width="16" height="10" rx="2"/>
              <path id="lockShackle" d="M8 11V7a4 4 0 0 1 8 0v4"/>
            </svg>
          </div>
          <div>
            <div class="big-value" id="doorValue">KAPALI</div>
            <div style="font-size:0.8rem;color:var(--muted)" id="doorDesc">Kasa kapağı kapalı konumda</div>
          </div>
        </div>

        <div class="hint" id="arduinoHint">Arduino bağlantısı bekleniyor (GPIO hazırlığı mevcut).</div>
      </article>

      <!-- Güvenli Kilit Switch -->
      <article class="card">
        <div class="card-header">
          <div class="card-title">
            <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M12 22s8-4 8-10V5l-8-3-8 3v7c0 6 8 10 8 10z"/></svg>
            Güvenli Kilit
          </div>
          <span class="tag" id="safeLockTag">DEVRE DIŞI</span>
        </div>

        <div class="switch-row" style="margin-top:4px;">
          <div>
            <div style="font-weight:700;font-size:1.05rem;" id="safeLockLabel">Normal Mod</div>
            <div style="font-size:0.8rem;color:var(--muted);margin-top:3px;">
              Açıkken el ile şifre doğru girilse bile kasa açılmaz.
            </div>
          </div>
          <label class="switch" aria-label="Güvenli Kilit">
            <input type="checkbox" id="safeLockSwitch">
            <span class="slider"></span>
          </label>
        </div>

        <div class="hint" id="safeLockHint">Arduino bağlantısı bekleniyor (TX2/RX2 UART).</div>
      </article>

      <!-- Kasaya En Yakın Cisim -->
      <article class="card">
        <div class="card-header">
          <div class="card-title">
            <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="12" cy="12" r="2"/><path d="M16.24 7.76a6 6 0 0 1 0 8.49m-8.48-.01a6 6 0 0 1 0-8.49m11.31-2.82a10 10 0 0 1 0 14.14m-14.14 0a10 10 0 0 1 0-14.14"/></svg>
            Kasaya En Yakın Cisim
          </div>
          <span class="tag ok" id="distTag">UZAK</span>
        </div>

        <div class="big-value" id="distValue">--<span>cm</span></div>

        <div class="meter-wrap">
          <div class="meter-track">
            <div class="meter-fill" id="meterFill"></div>
            <div class="meter-marker" id="meterMarker" title="Alarm eşiği"></div>
          </div>
          <div class="meter-labels">
            <span>0 cm</span>
            <span id="thresholdMarkerText">Eşik: 50 cm</span>
            <span>200+ cm</span>
          </div>
        </div>

        <div class="hint" id="distHint">HC-SR04 ultrasonik sensör ölçümü</div>
      </article>
    </section>

    <!-- Son Şifre Denemesi Bandı -->
    <section style="margin-bottom:14px;">
      <article class="card" style="padding:14px 18px;">
        <div class="card-header" style="margin-bottom:8px;">
          <div class="card-title">
            <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="3" y="11" width="18" height="11" rx="2"/><path d="M7 11V7a5 5 0 0 1 10 0v4"/></svg>
            Son Şifre Denemesi
          </div>
          <span class="tag" id="lastPwdTag">BEKLENİYOR</span>
        </div>
        <div style="display:flex;align-items:center;justify-content:space-between;gap:12px;flex-wrap:wrap;">
          <div>
            <div style="font-weight:700;font-size:1rem;" id="lastPwdTitle">Henüz şifre girişi yapılmadı</div>
            <div style="font-size:0.82rem;color:var(--muted);margin-top:2px;" id="lastPwdDetail">Arduino'dan her buton basışında sonuç ve güvenli kilit durumu buraya yansır.</div>
          </div>
          <div style="display:flex;align-items:center;gap:8px;flex-wrap:wrap;">
            <span class="tag" id="lastPwdLockTag">Güvenli Kilit: --</span>
            <span style="font-size:0.78rem;color:var(--dim);" id="lastPwdTime">--:--:--</span>
          </div>
        </div>
      </article>
    </section>

    <!-- Middle Grid: Chart + Controls -->
    <section class="grid-2">
      <!-- Canlı Mesafe Grafiği -->
      <article class="card">
        <div class="card-header">
          <div class="card-title">
            <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><polyline points="22 12 18 12 15 21 9 3 6 12 2 12"/></svg>
            Mesafe Geçmişi
          </div>
          <span class="tag accent">CANLI · 40 ÖLÇÜM</span>
        </div>
        <div class="chart-box">
          <canvas id="distanceChart"></canvas>
        </div>
        <div class="hint">Kesikli çizgi aktif alarm eşiğini gösterir.</div>
      </article>

      <!-- Kontrol & Ayarlar -->
      <article class="card">
        <div class="card-header">
          <div class="card-title">
            <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="12" cy="12" r="3"/><path d="M19.4 15a1.65 1.65 0 0 0 .33 1.82l.06.06a2 2 0 1 1-2.83 2.83l-.06-.06a1.65 1.65 0 0 0-1.82-.33 1.65 1.65 0 0 0-1 1.51V21a2 2 0 1 1-4 0v-.09A1.65 1.65 0 0 0 9 19.4a1.65 1.65 0 0 0-1.82.33l-.06.06a2 2 0 1 1-2.83-2.83l.06-.06a1.65 1.65 0 0 0 .33-1.82 1.65 1.65 0 0 0-1.51-1H3a2 2 0 1 1 0-4h.09A1.65 1.65 0 0 0 4.6 9a1.65 1.65 0 0 0-.33-1.82l-.06-.06a2 2 0 1 1 2.83-2.83l.06.06a1.65 1.65 0 0 0 1.82.33H9a1.65 1.65 0 0 0 1-1.51V3a2 2 0 1 1 4 0v.09a1.65 1.65 0 0 0 1 1.51 1.65 1.65 0 0 0 1.82-.33l.06-.06a2 2 0 1 1 2.83 2.83l-.06.06a1.65 1.65 0 0 0-.33 1.82V9c.26.6.85 1 1.51 1H21a2 2 0 1 1 0 4h-.09a1.65 1.65 0 0 0-1.51 1z"/></svg>
            Kontrol & Ayarlar
          </div>
        </div>

        <!-- Threshold -->
        <div class="control-group">
          <div class="control-label">
            <span>Alarm Eşik Mesafesi</span>
            <span style="color:var(--accent);font-variant-numeric:tabular-nums;" id="thresholdDisplay">50 cm</span>
          </div>
          <div class="range-row">
            <input type="range" id="thresholdRange" min="10" max="200" step="1" value="50">
            <input type="number" id="thresholdInput" min="10" max="200" value="50">
            <button class="btn-primary" id="saveThresholdBtn">Kaydet</button>
          </div>
        </div>

        <!-- Sensor / Alarm Toggle -->
        <div class="control-group">
          <div class="switch-row">
            <div>
              <div style="font-size:0.86rem;font-weight:600;">Yaklaşma Sensörü / Alarm</div>
              <div style="font-size:0.76rem;color:var(--muted);" id="sensorDesc">Aktif — yaklaşma uyarıları izleniyor</div>
            </div>
            <label class="switch green sm" aria-label="Sensör ve Alarm">
              <input type="checkbox" id="sensorSwitch" checked>
              <span class="slider"></span>
            </label>
          </div>
        </div>

        <!-- OLED Message -->
        <div class="control-group">
          <div class="control-label">
            <span>OLED Ekran Mesajı</span>
            <span style="font-size:0.72rem;color:var(--dim);" id="oledModeText">Otomatik</span>
          </div>
          <input type="text" id="oledInput" maxlength="40" placeholder="Örn: Dikkat! Kamera aktif">
          <div class="btn-row">
            <button class="btn-primary" id="sendOledBtn">Ekrana Gönder</button>
            <button class="btn-secondary" id="autoOledBtn">Otomatik Mod</button>
          </div>
        </div>
      </article>
    </section>

    <!-- Remote Door Control & Password Management -->
    <section class="grid-2" style="margin-bottom:14px;">
      <!-- Web'den Kasa Aç / Kilitle -->
      <article class="card">
        <div class="card-header">
          <div class="card-title">
            <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="3" y="11" width="18" height="11" rx="2"/><path d="M7 11V7a5 5 0 0 1 9.9-1"/></svg>
            Web'den Kasa Aç / Kilitle
          </div>
          <span class="tag accent">UZAKTAN</span>
        </div>
        <div style="font-size:0.78rem;color:var(--muted);">
          Anahtarları fiziksel DIP şifreye göre ayarlayıp kasayı açabilir veya şifresiz kilitleyebilirsiniz.
        </div>
        <div class="dip-grid" id="unlockDipGrid"></div>
        <div style="display:flex;justify-content:space-between;align-items:center;font-size:0.74rem;color:var(--dim);margin-bottom:10px;">
          <span>Üst (Yeşil) = ON · Alt = OFF</span>
          <span id="unlockDipCode" style="font-family:monospace;color:var(--muted);">10010100</span>
        </div>
        <div class="btn-row">
          <button class="btn-primary" id="webOpenBtn">Kasayı Aç</button>
          <button class="btn-secondary" id="webCloseBtn">Kasayı Kilitle</button>
        </div>
      </article>

      <!-- Manuel DIP Şifreyi Düzenle -->
      <article class="card">
        <div class="card-header">
          <div class="card-title">
            <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M12 20h9"/><path d="M16.5 3.5a2.121 2.121 0 0 1 3 3L7 19l-4 1 1-4L16.5 3.5z"/></svg>
            Manuel DIP Şifre Düzenle
          </div>
          <span class="tag">8 ANAHTAR</span>
        </div>
        <div class="control-label" style="margin-bottom:2px;">
          <span>Mevcut Şifre</span>
          <span id="curPwdCode" style="font-family:monospace;color:var(--dim);font-size:0.72rem;">10010100</span>
        </div>
        <div class="dip-grid" id="curPwdGrid" style="margin-top:4px;"></div>

        <div class="control-label" style="margin-bottom:2px;">
          <span>Yeni Şifre</span>
          <span id="newPwdCode" style="font-family:monospace;color:var(--accent);font-size:0.72rem;">10010100</span>
        </div>
        <div class="dip-grid" id="newPwdGrid" style="margin-top:4px;"></div>

        <div class="btn-row">
          <button class="btn-primary" id="savePwdBtn">Şifreyi Güncelle</button>
        </div>
      </article>
    </section>

    <!-- Bottom: Alarm & Event Logs -->
    <section class="card">
      <div class="card-header">
        <div class="card-title">
          <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M14 2H6a2 2 0 0 0-2 2v16a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2V8z"/><polyline points="14 2 14 8 20 8"/><line x1="16" y1="13" x2="8" y2="13"/><line x1="16" y1="17" x2="8" y2="17"/></svg>
          Yaklaşma & Olay Kayıtları
        </div>
        <button class="btn-danger-soft" id="clearLogsBtn">Kayıtları Temizle</button>
      </div>
      <div class="log-list" id="logList">
        <div class="log-item"><div class="log-left"><span class="log-dot info"></span><span class="log-msg">Kayıtlar yükleniyor...</span></div><span class="log-time">--:--:--</span></div>
      </div>
    </section>
  </div>

  <!-- Toast -->
  <div class="toast" id="toast"></div>

  <!-- Auth Modal -->
  <div class="modal-backdrop" id="authModal">
    <div class="modal">
      <h2 style="font-size:1.1rem;">Panel Girişi</h2>
      <p style="font-size:0.82rem;color:var(--muted);">ESP-32 güvenlik paneline erişmek için belirlediğiniz panel şifresini girin.</p>
      <input type="password" id="authPassInput" placeholder="Panel şifresi">
      <button class="btn-primary" id="authSubmitBtn">Giriş Yap</button>
      <span id="authErr" style="font-size:0.76rem;color:var(--danger);display:none;">Şifre hatalı.</span>
    </div>
  </div>

  <!-- PWA Install Guide Modal -->
  <div class="modal-backdrop" id="installModal">
    <div class="modal">
      <h2 style="font-size:1.08rem;">Telefona Uygulama Olarak Ekle</h2>
      <p style="font-size:0.8rem;color:var(--muted);">Kasa Kontrol panelini ana ekranınıza ekleyip tam ekran uygulama gibi kullanabilirsiniz.</p>
      <div class="install-steps">
        <div class="install-step"><strong>Android (Chrome):</strong> Sağ üstteki <strong>⋮</strong> menüsüne dokunun ve <strong>"Uygulamayı yükle"</strong> veya <strong>"Ana ekrana ekle"</strong> seçeneğini seçin.</div>
        <div class="install-step"><strong>iPhone / iPad (Safari):</strong> Alt çubuktaki <strong>Paylaş</strong> simgesine dokunun ve <strong>"Ana Ekrana Ekle"</strong> seçeneğini seçin.</div>
        <div class="install-step" style="font-size:0.74rem;"><strong>Not:</strong> Yerel <code>http://</code> IP adreslerinde tarayıcılar otomatik yükleme penceresi açmayabilir; yukarıdaki menüden yine ana ekrana ekleyebilirsiniz.</div>
      </div>
      <button class="btn-primary" id="installModalCloseBtn">Tamam</button>
    </div>
  </div>

  <script>
    (function () {
      const MAX_POINTS = 40;
      const historyData = [];
      let isDemo = false;
      let isSavingThreshold = false;
      let authToken = sessionStorage.getItem("kasa_token") || "";

      // Demo state
      const demoState = {
        distance: 118,
        threshold: 50,
        alarmActive: false,
        sensorEnabled: true,
        safeLock: false,
        arduinoSafeLock: false,
        doorOpen: false,
        arduinoConnected: false,
        lastPwdResult: "none",
        lastPwdCorrect: false,
        lastPwdSafeLock: false,
        lastPwdTime: "",
        oledCustom: "",
        wifiRssi: -58,
        ip: "192.168.1.42",
        logs: []
      };

      const el = (id) => document.getElementById(id);

      function nowStr() {
        return new Date().toLocaleTimeString("tr-TR", { hour12: false });
      }

      function showToast(msg) {
        const t = el("toast");
        t.textContent = msg;
        t.classList.add("show");
        clearTimeout(t._timer);
        t._timer = setTimeout(() => t.classList.remove("show"), 2400);
      }

      function authHeaders() {
        const h = { "Content-Type": "application/json" };
        if (authToken) h["X-Auth-Token"] = authToken;
        return h;
      }

      function addDemoLog(level, msg) {
        demoState.logs.unshift({ time: nowStr(), level, msg });
        if (demoState.logs.length > 25) demoState.logs.pop();
      }

      function setConn(mode, text) {
        const pill = el("connPill");
        pill.className = "pill " + mode;
        el("connText").textContent = text;
      }

      function renderUI(data) {
        el("lastUpdate").textContent = nowStr();

        // Wi-Fi pill
        const wifiTxt = data.ip ? `IP: ${data.ip}` : "Wi-Fi: Bağlı";
        el("wifiPill").textContent = data.wifiRssi ? `${wifiTxt} (${data.wifiRssi} dBm)` : wifiTxt;

        // Hero Banner
        const hero = el("heroBanner");
        const heroTitle = el("heroTitle");
        const heroSub = el("heroSub");
        const heroIcon = el("heroIcon");

        hero.className = "hero";
        if (!data.sensorEnabled) {
          hero.classList.add("state-off");
          heroTitle.textContent = "Sensör / Alarm Devre Dışı";
          heroSub.textContent = "Yaklaşma ölçümü ve alarm uyarıları şu anda durduruldu.";
          heroIcon.innerHTML = '<path d="M18.36 6.64a9 9 0 1 1-12.73 0"/><line x1="12" y1="2" x2="12" y2="12"/>';
        } else if (data.alarmActive) {
          hero.classList.add("state-alert");
          heroTitle.textContent = "Yaklaşma Uyarısı!";
          heroSub.textContent = `Kasaya ${data.distance} cm mesafede cisim algılandı! (Eşik: ${data.threshold} cm)`;
          heroIcon.innerHTML = '<path d="M10.29 3.86L1.82 18a2 2 0 0 0 1.71 3h16.94a2 2 0 0 0 1.71-3L13.71 3.86a2 2 0 0 0-3.42 0z"/><line x1="12" y1="9" x2="12" y2="13"/><line x1="12" y1="17" x2="12.01" y2="17"/>';
        } else if (data.safeLock) {
          hero.classList.add("state-locked");
          heroTitle.textContent = "Güvenli Kilit Aktif";
          heroSub.textContent = "Kasa güvende. Doğru şifre el ile girilse bile açılmaya kapalı.";
          heroIcon.innerHTML = '<path d="M12 22s8-4 8-10V5l-8-3-8 3v7c0 6 8 10 8 10z"/>';
        } else {
          hero.classList.add("state-ok");
          heroTitle.textContent = "Kasa Güvende";
          heroSub.textContent = `Yakınlık sensörü aktif. Eşik (${data.threshold} cm) altında cisim yok.`;
          heroIcon.innerHTML = '<path d="M20 6L9 17l-5-5"/>';
        }

        // Door Card
        const doorOpen = Boolean(data.doorOpen);
        el("doorValue").textContent = doorOpen ? "AÇIK" : "KAPALI";
        el("doorTag").textContent = doorOpen ? "AÇIK" : "KİLİTLİ";
        el("doorTag").className = "tag " + (doorOpen ? "danger" : "ok");
        el("doorCircle").className = "status-circle" + (doorOpen ? " open" : "");
        el("doorDesc").textContent = doorOpen ? "Kasa kapağı açık konumda" : "Kasa kapağı kapalı konumda";
        el("lockShackle").setAttribute(
          "d",
          doorOpen ? "M8 11V7a4 4 0 0 1 7.6-1.7" : "M8 11V7a4 4 0 0 1 8 0v4"
        );
        el("arduinoHint").textContent = data.arduinoConnected
          ? "Arduino kilit modülü bağlı (TX2/RX2 UART)."
          : "Arduino bağlantısı bekleniyor (TX2/RX2 UART).";

        // Safe Lock Card
        if (document.activeElement !== el("safeLockSwitch")) {
          el("safeLockSwitch").checked = Boolean(data.safeLock);
        }
        el("safeLockTag").textContent = data.safeLock ? "AKTİF" : "DEVRE DIŞI";
        el("safeLockTag").className = "tag " + (data.safeLock ? "warn" : "");
        el("safeLockLabel").textContent = data.safeLock ? "Bloklama Açık" : "Normal Mod";
        if (data.arduinoConnected) {
          const synced = Boolean(data.arduinoSafeLock) === Boolean(data.safeLock);
          el("safeLockHint").textContent = synced
            ? `Arduino onayı: Güvenli Kilit ${data.arduinoSafeLock ? "AKTİF" : "KAPALI"}.`
            : "Senkronize ediliyor... Arduino'ya komut gönderildi.";
        } else {
          el("safeLockHint").textContent = "Arduino bağlantısı yok — TX2/RX2 ve GND kablolarını kontrol edin.";
        }

        // Last Password Attempt Banner
        const pwdRes = data.lastPwdResult || "none";
        const pwdTag = el("lastPwdTag");
        const pwdLockTag = el("lastPwdLockTag");
        el("lastPwdTime").textContent = data.lastPwdTime || "--:--:--";
        if (pwdRes === "ok") {
          pwdTag.textContent = "DOĞRU";
          pwdTag.className = "tag ok";
          el("lastPwdTitle").textContent = "Şifre DOĞRU girildi";
          el("lastPwdDetail").textContent = "Güvenli Kilit kapalı olduğu için kasa kapağı açıldı.";
          pwdLockTag.textContent = `Güvenli Kilit: ${data.lastPwdSafeLock ? "AKTİF" : "KAPALI"}`;
          pwdLockTag.className = "tag " + (data.lastPwdSafeLock ? "warn" : "ok");
        } else if (pwdRes === "wrong") {
          pwdTag.textContent = "YANLIŞ";
          pwdTag.className = "tag danger";
          el("lastPwdTitle").textContent = "Şifre YANLIŞ girildi";
          el("lastPwdDetail").textContent = "Hatalı şifre denemesi — kasa kilitli kaldı.";
          pwdLockTag.textContent = `Güvenli Kilit: ${data.lastPwdSafeLock ? "AKTİF" : "KAPALI"}`;
          pwdLockTag.className = "tag " + (data.lastPwdSafeLock ? "warn" : "");
        } else if (pwdRes === "blocked") {
          pwdTag.textContent = "BLOKLANDI";
          pwdTag.className = "tag warn";
          el("lastPwdTitle").textContent = data.lastPwdCorrect
            ? "Şifre DOĞRU ama BLOKLANDI"
            : "Şifre YANLIŞ ve BLOKLANDI";
          el("lastPwdDetail").textContent = "Güvenli Kilit AKTİF olduğu için kasa açılmadı.";
          pwdLockTag.textContent = "Güvenli Kilit: AKTİF";
          pwdLockTag.className = "tag warn";
        } else {
          pwdTag.textContent = "BEKLENİYOR";
          pwdTag.className = "tag";
          el("lastPwdTitle").textContent = "Henüz şifre girişi yapılmadı";
          el("lastPwdDetail").textContent = "Arduino'dan her buton basışında sonuç ve güvenli kilit durumu buraya yansır.";
          pwdLockTag.textContent = `Güvenli Kilit: ${data.safeLock ? "AKTİF" : "KAPALI"}`;
          pwdLockTag.className = "tag " + (data.safeLock ? "warn" : "");
        }

        // Closest Object / Distance Card
        const validDist = data.sensorEnabled && data.distance > 0;
        el("distValue").innerHTML = validDist ? `${data.distance}<span>cm</span>` : `--<span>cm</span>`;
        const fill = el("meterFill");
        const pct = validDist ? Math.min(100, Math.max(2, (data.distance / 200) * 100)) : 0;
        const markerPct = Math.min(98, Math.max(2, (data.threshold / 200) * 100));
        fill.style.width = pct + "%";
        el("meterMarker").style.left = markerPct + "%";
        el("thresholdMarkerText").textContent = `Eşik: ${data.threshold} cm`;

        if (!data.sensorEnabled) {
          el("distTag").textContent = "KAPALI";
          el("distTag").className = "tag";
          fill.style.background = "#475569";
          el("distHint").textContent = "Ölçüm durduruldu";
        } else if (!validDist) {
          el("distTag").textContent = "MENZİL DIŞI";
          el("distTag").className = "tag ok";
          fill.style.background = "linear-gradient(90deg, #10b981, #34d399)";
          el("distHint").textContent = "Sensör menzilinde cisim algılanmadı";
        } else if (data.distance <= data.threshold) {
          el("distTag").textContent = "KRİTİK";
          el("distTag").className = "tag danger";
          fill.style.background = "linear-gradient(90deg, #e11d48, #fb7185)";
          el("distHint").textContent = "Cisim alarm eşiğinin içinde!";
        } else if (data.distance <= data.threshold + 30) {
          el("distTag").textContent = "DİKKAT";
          el("distTag").className = "tag warn";
          fill.style.background = "linear-gradient(90deg, #d97706, #fbbf24)";
          el("distHint").textContent = "Cisim eşik sınırına yaklaşıyor";
        } else {
          el("distTag").textContent = "UZAK";
          el("distTag").className = "tag ok";
          fill.style.background = "linear-gradient(90deg, #059669, #34d399)";
          el("distHint").textContent = "HC-SR04 ultrasonik sensör ölçümü";
        }

        // Controls sync
        if (!isSavingThreshold && document.activeElement !== el("thresholdRange") && document.activeElement !== el("thresholdInput")) {
          el("thresholdRange").value = data.threshold;
          el("thresholdInput").value = data.threshold;
          el("thresholdDisplay").textContent = `${data.threshold} cm`;
        }

        el("sensorSwitch").checked = Boolean(data.sensorEnabled);
        el("sensorDesc").textContent = data.sensorEnabled
          ? "Aktif — yaklaşma uyarıları izleniyor"
          : "Kapalı — alarm ve sensör pasif";

        el("oledModeText").textContent = data.oledCustom ? `Özel: "${data.oledCustom}"` : "Otomatik";

        // History
        const point = validDist ? Math.min(220, data.distance) : null;
        historyData.push(point);
        if (historyData.length > MAX_POINTS) historyData.shift();
        drawChart(Number(data.threshold) || 50);

        // Logs
        renderLogs(data.logs || []);
      }

      function renderLogs(logs) {
        const box = el("logList");
        if (!logs.length) {
          box.innerHTML = '<div class="log-item"><div class="log-left"><span class="log-dot info"></span><span class="log-msg">Henüz kayıt yok.</span></div><span class="log-time">--:--:--</span></div>';
          return;
        }
        box.innerHTML = logs.map((item) => {
          const lvl = item.level || "info";
          const safeMsg = String(item.msg || "")
            .replace(/&/g, "&amp;")
            .replace(/</g, "&lt;")
            .replace(/>/g, "&gt;");
          return `<div class="log-item"><div class="log-left"><span class="log-dot ${lvl}"></span><span class="log-msg">${safeMsg}</span></div><span class="log-time">${item.time || ""}</span></div>`;
        }).join("");
      }

      function drawChart(threshold) {
        const canvas = el("distanceChart");
        const rect = canvas.getBoundingClientRect();
        if (rect.width === 0 || rect.height === 0) return;

        const dpr = window.devicePixelRatio || 1;
        canvas.width = Math.round(rect.width * dpr);
        canvas.height = Math.round(rect.height * dpr);

        const ctx = canvas.getContext("2d");
        ctx.scale(dpr, dpr);

        const W = rect.width;
        const H = rect.height;
        const pad = { top: 18, right: 16, bottom: 24, left: 40 };
        const plotW = W - pad.left - pad.right;
        const plotH = H - pad.top - pad.bottom;
        const maxY = 200;

        ctx.clearRect(0, 0, W, H);

        // Grid lines
        ctx.strokeStyle = "rgba(148, 163, 184, 0.12)";
        ctx.fillStyle = "#64748b";
        ctx.font = "11px sans-serif";
        ctx.textAlign = "right";
        ctx.textBaseline = "middle";
        for (let v = 0; v <= maxY; v += 50) {
          const y = pad.top + plotH - (v / maxY) * plotH;
          ctx.beginPath();
          ctx.moveTo(pad.left, y);
          ctx.lineTo(W - pad.right, y);
          ctx.stroke();
          ctx.fillText(v + "", pad.left - 8, y);
        }

        // Threshold dashed line
        const ty = pad.top + plotH - (Math.min(maxY, threshold) / maxY) * plotH;
        ctx.save();
        ctx.setLineDash([6, 5]);
        ctx.strokeStyle = "rgba(244, 63, 94, 0.85)";
        ctx.lineWidth = 1.5;
        ctx.beginPath();
        ctx.moveTo(pad.left, ty);
        ctx.lineTo(W - pad.right, ty);
        ctx.stroke();
        ctx.restore();

        ctx.fillStyle = "#fb7185";
        ctx.textAlign = "left";
        ctx.fillText(`Eşik ${threshold} cm`, pad.left + 6, Math.max(pad.top + 8, ty - 10));

        // Data line
        const validPts = historyData
          .map((v, i) => ({ v, i }))
          .filter((p) => p.v !== null);

        if (validPts.length < 2) return;

        const stepX = plotW / Math.max(1, MAX_POINTS - 1);
        const startOffset = MAX_POINTS - historyData.length;

        const grad = ctx.createLinearGradient(0, pad.top, 0, pad.top + plotH);
        grad.addColorStop(0, "rgba(56, 189, 248, 0.35)");
        grad.addColorStop(1, "rgba(56, 189, 248, 0.0)");

        ctx.beginPath();
        let started = false;
        let firstX = 0, lastX = 0;
        historyData.forEach((v, idx) => {
          if (v === null) return;
          const x = pad.left + (startOffset + idx) * stepX;
          const y = pad.top + plotH - (Math.min(maxY, v) / maxY) * plotH;
          if (!started) {
            ctx.moveTo(x, y);
            firstX = x;
            started = true;
          } else {
            ctx.lineTo(x, y);
          }
          lastX = x;
        });

        ctx.strokeStyle = "#38bdf8";
        ctx.lineWidth = 2.4;
        ctx.lineJoin = "round";
        ctx.stroke();

        // Fill under line
        ctx.lineTo(lastX, pad.top + plotH);
        ctx.lineTo(firstX, pad.top + plotH);
        ctx.closePath();
        ctx.fillStyle = grad;
        ctx.fill();

        // Last point dot
        const last = validPts[validPts.length - 1];
        const lx = pad.left + (startOffset + last.i) * stepX;
        const ly = pad.top + plotH - (Math.min(maxY, last.v) / maxY) * plotH;
        ctx.beginPath();
        ctx.arc(lx, ly, 4.5, 0, Math.PI * 2);
        ctx.fillStyle = last.v <= threshold ? "#f43f5e" : "#38bdf8";
        ctx.fill();
        ctx.strokeStyle = "#070b14";
        ctx.lineWidth = 2;
        ctx.stroke();
      }

      async function apiPost(path, body) {
        if (isDemo) return null;
        const res = await fetch(path, {
          method: "POST",
          headers: authHeaders(),
          body: JSON.stringify(body || {})
        });
        if (res.status === 401) {
          el("authModal").classList.add("open");
          throw new Error("unauthorized");
        }
        return res.json();
      }

      async function pollStatus() {
        if (isDemo) {
          tickDemo();
          return;
        }
        try {
          const res = await fetch("/api/status", { headers: authHeaders(), cache: "no-store" });
          if (res.status === 401) {
            setConn("offline", "GİRİŞ GEREKLİ");
            el("authModal").classList.add("open");
            return;
          }
          if (!res.ok) throw new Error("http");
          const data = await res.json();
          setConn("live", "CANLI");
          renderUI(data);
        } catch (err) {
          if (historyData.length === 0 && (location.protocol === "file:" || location.hostname === "" || location.hostname === "localhost")) {
            enableDemo();
          } else {
            setConn("offline", "BAĞLANTI KOPUK");
          }
        }
      }

      function enableDemo() {
        isDemo = true;
        setConn("demo", "DEMO MODU");
        el("demoBar").classList.add("visible");
        addDemoLog("info", "Önizleme modu başlatıldı (ESP-32 bağlı değil).");
        for (let i = 0; i < 12; i++) {
          historyData.push(Math.round(95 + Math.sin(i * 0.6) * 28));
        }
        renderUI(demoState);
      }

      let demoTick = 0;
      function tickDemo() {
        demoTick++;
        if (demoState.sensorEnabled) {
          // Simulate occasional closer object
          let base = 115 + Math.sin(demoTick * 0.35) * 35;
          if (demoTick % 14 >= 9 && demoTick % 14 <= 11) {
            base = 28 + Math.random() * 14;
          }
          demoState.distance = Math.max(8, Math.round(base + (Math.random() * 8 - 4)));
          const wasAlarm = demoState.alarmActive;
          demoState.alarmActive = demoState.distance > 0 && demoState.distance <= demoState.threshold;
          if (demoState.alarmActive && !wasAlarm) {
            addDemoLog("alarm", `Yaklaşma uyarısı! En yakın cisim: ${demoState.distance} cm`);
          }
        } else {
          demoState.alarmActive = false;
        }
        renderUI(demoState);
      }

      // Event bindings
      el("safeLockSwitch").addEventListener("change", async (e) => {
        const val = e.target.checked;
        if (isDemo) {
          demoState.safeLock = val;
          addDemoLog(val ? "warn" : "ok", val ? "Güvenli Kilit açıldı (manuel şifre bloklandı)." : "Güvenli Kilit kapatıldı.");
          renderUI(demoState);
          showToast(val ? "Güvenli Kilit aktif" : "Güvenli Kilit kapalı");
          return;
        }
        try {
          await apiPost("/api/control", { safeLock: val });
          showToast(val ? "Güvenli Kilit aktif" : "Güvenli Kilit kapalı");
          pollStatus();
        } catch {}
      });

      el("sensorSwitch").addEventListener("change", async (e) => {
        const val = e.target.checked;
        if (isDemo) {
          demoState.sensorEnabled = val;
          addDemoLog("info", val ? "Sensör / alarm aktif edildi." : "Sensör / alarm kapatıldı.");
          renderUI(demoState);
          showToast(val ? "Sensör açıldı" : "Sensör kapatıldı");
          return;
        }
        try {
          await apiPost("/api/control", { sensorEnabled: val });
          showToast(val ? "Sensör açıldı" : "Sensör kapatıldı");
          pollStatus();
        } catch {}
      });

      el("thresholdRange").addEventListener("input", (e) => {
        el("thresholdInput").value = e.target.value;
        el("thresholdDisplay").textContent = `${e.target.value} cm`;
      });

      el("thresholdInput").addEventListener("input", (e) => {
        const v = Math.min(200, Math.max(10, Number(e.target.value) || 50));
        el("thresholdRange").value = v;
        el("thresholdDisplay").textContent = `${v} cm`;
      });

      el("saveThresholdBtn").addEventListener("click", async () => {
        const val = Math.min(200, Math.max(10, Number(el("thresholdInput").value) || 50));
        isSavingThreshold = true;
        if (isDemo) {
          demoState.threshold = val;
          addDemoLog("info", `Alarm eşiği ${val} cm olarak güncellendi.`);
          renderUI(demoState);
          showToast(`Eşik kaydedildi: ${val} cm`);
          isSavingThreshold = false;
          return;
        }
        try {
          await apiPost("/api/control", { threshold: val });
          showToast(`Eşik kaydedildi: ${val} cm`);
          await pollStatus();
        } catch {}
        isSavingThreshold = false;
      });

      el("sendOledBtn").addEventListener("click", async () => {
        const msg = el("oledInput").value.trim();
        if (!msg) {
          showToast("Lütfen bir mesaj yazın.");
          return;
        }
        if (isDemo) {
          demoState.oledCustom = msg;
          addDemoLog("info", `OLED mesajı gönderildi: "${msg}"`);
          renderUI(demoState);
          showToast("OLED ekranı güncellendi");
          return;
        }
        try {
          await apiPost("/api/oled", { message: msg });
          showToast("OLED ekranı güncellendi");
          pollStatus();
        } catch {}
      });

      el("autoOledBtn").addEventListener("click", async () => {
        el("oledInput").value = "";
        if (isDemo) {
          demoState.oledCustom = "";
          addDemoLog("info", "OLED ekranı otomatik moda döndü.");
          renderUI(demoState);
          showToast("OLED otomatik modda");
          return;
        }
        try {
          await apiPost("/api/oled", { message: "" });
          showToast("OLED otomatik modda");
          pollStatus();
        } catch {}
      });

      el("clearLogsBtn").addEventListener("click", async () => {
        if (isDemo) {
          demoState.logs = [];
          renderUI(demoState);
          showToast("Kayıtlar temizlendi");
          return;
        }
        try {
          await apiPost("/api/logs/clear", {});
          showToast("Kayıtlar temizlendi");
          pollStatus();
        } catch {}
      });

      el("demoToggleDoor").addEventListener("click", () => {
        if (!isDemo) return;
        demoState.doorOpen = !demoState.doorOpen;
        addDemoLog(demoState.doorOpen ? "warn" : "ok", demoState.doorOpen ? "Demo: Kasa kapağı açıldı." : "Demo: Kasa kapağı kapandı.");
        renderUI(demoState);
      });

      el("authSubmitBtn").addEventListener("click", async () => {
        const pw = el("authPassInput").value;
        authToken = pw;
        sessionStorage.setItem("kasa_token", pw);
        el("authErr").style.display = "none";
        try {
          const res = await fetch("/api/status", { headers: authHeaders() });
          if (res.status === 401) {
            el("authErr").style.display = "block";
            return;
          }
          el("authModal").classList.remove("open");
          pollStatus();
        } catch {
          el("authErr").style.display = "block";
        }
      });

      window.addEventListener("resize", () => drawChart(Number(el("thresholdInput").value) || 50));

      // Interactive 8-bit DIP switch builder (INPUT_PULLUP: 0 = ON, 1 = OFF)
      let demoDipPassword = "10010100";
      function createDipPicker(containerId, codeLabelId, initialBits) {
        const state = initialBits.split("").map((ch) => (ch === "0" ? "0" : "1"));
        const root = el(containerId);
        const label = el(codeLabelId);

        function render() {
          root.innerHTML = "";
          state.forEach((bit, idx) => {
            const isOn = bit === "0";
            const btn = document.createElement("button");
            btn.type = "button";
            btn.className = "dip-btn" + (isOn ? " on" : "");
            btn.innerHTML = `<span class="dip-num">${idx + 1}</span><span class="dip-bar"></span><span>${isOn ? "ON" : "OFF"}</span>`;
            btn.addEventListener("click", () => {
              state[idx] = state[idx] === "0" ? "1" : "0";
              render();
            });
            root.appendChild(btn);
          });
          label.textContent = state.join("");
        }

        render();
        return { get: () => state.join("") };
      }

      const unlockPicker = createDipPicker("unlockDipGrid", "unlockDipCode", "11111111");
      const curPwdPicker = createDipPicker("curPwdGrid", "curPwdCode", "11111111");
      const newPwdPicker = createDipPicker("newPwdGrid", "newPwdCode", "10010100");

      el("webOpenBtn").addEventListener("click", async () => {
        const pw = unlockPicker.get();
        if (isDemo) {
          demoState.lastPwdTime = nowStr();
          demoState.lastPwdSafeLock = demoState.safeLock;
          if (pw === demoDipPassword) {
            demoState.doorOpen = true;
            demoState.lastPwdResult = "ok";
            demoState.lastPwdCorrect = true;
            addDemoLog("ok", "Demo: Web panelinden DOĞRU şifre ile kasa açıldı.");
            showToast("Kasa açıldı");
          } else {
            demoState.lastPwdResult = "wrong";
            demoState.lastPwdCorrect = false;
            addDemoLog("alarm", "Demo: Web panelinden YANLIŞ şifre girildi!");
            showToast("Şifre yanlış!");
          }
          renderUI(demoState);
          return;
        }
        try {
          const res = await fetch("/api/door", {
            method: "POST",
            headers: authHeaders(),
            body: JSON.stringify({ action: "open", password: pw })
          });
          if (res.status === 401) {
            el("authModal").classList.add("open");
            return;
          }
          const data = await res.json();
          if (res.ok && data.ok) {
            showToast("Doğru şifre — kasa açılıyor!");
          } else {
            showToast("Şifre yanlış! Kasa açılmadı.");
          }
          pollStatus();
        } catch {
          showToast("Bağlantı hatası!");
        }
      });

      el("webCloseBtn").addEventListener("click", async () => {
        if (isDemo) {
          demoState.doorOpen = false;
          addDemoLog("info", "Demo: Web panelinden kasa kilitlendi.");
          renderUI(demoState);
          showToast("Kasa kilitlendi");
          return;
        }
        try {
          await apiPost("/api/door", { action: "close" });
          showToast("Kasa kilitlendi");
          pollStatus();
        } catch {}
      });

      el("savePwdBtn").addEventListener("click", async () => {
        const cur = curPwdPicker.get();
        const nxt = newPwdPicker.get();
        if (isDemo) {
          if (cur !== demoDipPassword) {
            addDemoLog("warn", "Demo: Mevcut şifre yanlış olduğu için güncellenmedi.");
            renderUI(demoState);
            showToast("Mevcut şifre yanlış!");
            return;
          }
          demoDipPassword = nxt;
          addDemoLog("info", "Demo: Manuel DIP şifre güncellendi.");
          renderUI(demoState);
          showToast("Yeni şifre kaydedildi (Demo)");
          return;
        }
        try {
          const res = await fetch("/api/password", {
            method: "POST",
            headers: authHeaders(),
            body: JSON.stringify({ current: cur, next: nxt })
          });
          if (res.status === 401) {
            el("authModal").classList.add("open");
            return;
          }
          const data = await res.json();
          if (res.ok && data.ok) {
            showToast("Manuel DIP şifre güncellendi!");
          } else if (data.error === "wrong_password") {
            showToast("Mevcut şifre yanlış!");
          } else {
            showToast("Geçersiz şifre!");
          }
          pollStatus();
        } catch {
          showToast("Bağlantı hatası!");
        }
      });

      // PWA Kurulum & Service Worker
      const installBtn = el("installBtn");
      const installModal = el("installModal");
      const isStandalone =
        window.matchMedia("(display-mode: standalone)").matches ||
        window.navigator.standalone === true;
      let deferredInstallPrompt = null;

      if (isStandalone) {
        installBtn.classList.add("hidden");
      }

      window.addEventListener("beforeinstallprompt", (e) => {
        e.preventDefault();
        deferredInstallPrompt = e;
        if (!isStandalone) installBtn.classList.remove("hidden");
      });

      window.addEventListener("appinstalled", () => {
        deferredInstallPrompt = null;
        installBtn.classList.add("hidden");
        showToast("Kasa Kontrol telefonunuza yüklendi!");
      });

      installBtn.addEventListener("click", async () => {
        if (deferredInstallPrompt) {
          deferredInstallPrompt.prompt();
          const { outcome } = await deferredInstallPrompt.userChoice;
          deferredInstallPrompt = null;
          if (outcome === "accepted") {
            installBtn.classList.add("hidden");
          }
        } else {
          installModal.classList.add("open");
        }
      });

      el("installModalCloseBtn").addEventListener("click", () => {
        installModal.classList.remove("open");
      });

      installModal.addEventListener("click", (e) => {
        if (e.target === installModal) installModal.classList.remove("open");
      });

      if ("serviceWorker" in navigator && window.isSecureContext) {
        navigator.serviceWorker.register("/sw.js").catch(() => {});
      }

      pollStatus();
      setInterval(pollStatus, 1000);
    })();
  </script>
</body>
</html>
)rawliteral";

#endif // WEB_UI_H

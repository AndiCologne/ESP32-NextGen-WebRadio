const char MAIN_page[] PROGMEM = R"=====(<!DOCTYPE html>
<html lang="de">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Webradio WLAN</title>
<style>
*{box-sizing:border-box}
body{margin:0;background:#f3f1ec;color:#1d1d1f;font:16px/1.4 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;display:flex;justify-content:center;padding:24px 12px}
.card{background:#fff;border:1px solid #e3e0d8;border-radius:14px;padding:22px;max-width:420px;width:100%}
h1{margin:0 0 4px;font-size:1.3rem}
p.sub{margin:0 0 18px;color:#6e6e73}
label{display:block;font-weight:600;margin:14px 0 6px}
input{width:100%;padding:10px 12px;border:1px solid #e3e0d8;border-radius:8px;font:inherit}
input:focus{outline:none;border-color:#d9480f}
button{margin-top:20px;width:100%;background:#d9480f;color:#fff;border:0;border-radius:10px;padding:12px;font:600 1rem system-ui,sans-serif;cursor:pointer}
.msg{color:#2b8a3e;font-weight:600}
</style>
</head>
<body>
<div class="card">
  <h1>&#128251; Webradio</h1>
  <p class="sub">WLAN-Einstellungen</p>
  *mark1begin*
  <form method="POST">
    <label for="ssid">WLAN-Name (SSID)</label>
    <input type="text" id="ssid" name="ssid" value="*ssid*" autocomplete="off">
    <label for="pw">WLAN-Passwort</label>
    <input type="password" id="pw" name="password" value="*password*">
    <button type="submit">Speichern &amp; verbinden</button>
  </form>
  *mark1end*
  *feedback*
</div>
</body>
</html>
)=====";

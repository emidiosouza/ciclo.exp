#include "WifiOTA.h"

WifiOTA::WifiOTA(const char* apSsid, const char* apPass)
  : _apSsid(apSsid), _apPass(apPass) {}

// ─── NVS ─────────────────────────────────────────────────────────────────────
void WifiOTA::_salvarWifi(const String& ssid, const String& pass) {
  _prefs.begin("wifi", false);
  _prefs.putString("ssid", ssid);
  _prefs.putString("pass", pass);
  _prefs.end();
}

bool WifiOTA::_carregarWifi(String& ssid, String& pass) {
  _prefs.begin("wifi", true);
  ssid = _prefs.getString("ssid", "");
  pass = _prefs.getString("pass", "");
  _prefs.end();
  return ssid.length() > 0;
}

// ─── Rotas HTTP ───────────────────────────────────────────────────────────────
void WifiOTA::_setupRoutes() {

  // ─── GET / ─────────────────────────────────────────────────────────────────
  _server.on("/", HTTP_GET, [this]() {
    if (_state == CONNECTING) {
      _server.send(200, "text/html",
        "<meta charset='UTF-8'>"
        "<body style='font-family:monospace;background:#111;color:#eee;padding:1.5em'>"
        "<p style='color:#7cf'>armação.exp</p>"
        "<p style='color:#555'>conectando a <strong>" + _ssid + "</strong>...</p>"
        "<p><a href='/' style='color:#7cf'>atualizar</a></p>"
        "</body>"
      );
      return;
    }

    if (_state == CONNECTED) {
      String ip = WiFi.localIP().toString();
      _server.send(200, "text/html",
        "<meta charset='UTF-8'>"
        "<body style='font-family:monospace;background:#111;color:#eee;padding:1.5em;max-width:400px;margin:0 auto'>"
        "<p style='color:#7cf;font-size:1.1em'>armação.exp</p>"
        "<p style='color:#555;font-size:0.8em'>wifi config</p>"
        "<p>conectado: <strong>" + _ssid + "</strong></p>"
        "<p style='color:#888;font-size:0.85em'>IP: " + ip + "</p>"
        "<form method='POST' action='/disconnect'>"
        "<button type='submit' style='width:100%;padding:0.7em;background:#a33;color:white;border:none;font-family:monospace;cursor:pointer;letter-spacing:0.05em;border-radius:4px;margin-top:1em'>desconectar</button>"
        "</form>"
        "</body>"
      );
      return;
    }

    int n = WiFi.scanComplete();
    if (n == WIFI_SCAN_RUNNING) {
      _server.send(200, "text/html",
        "<meta charset='UTF-8'>"
        "<meta http-equiv='refresh' content='2;url=/'>"
        "<body style='font-family:monospace;background:#111;color:#eee;padding:1.5em'>"
        "<p style='color:#7cf'>armação.exp</p>"
        "<p style='color:#555'>buscando redes...</p>"
        "</body>"
      );
      return;
    }

    String html = R"(
      <!DOCTYPE html>
      <html lang='pt-BR'>
      <head>
        <meta charset='UTF-8'>
        <meta name='viewport' content='width=device-width, initial-scale=1'>
        <title>armacao</title>
        <style>
          body { background:#111; color:#eee; font-family:monospace; padding:1.5em; max-width:400px; margin:0 auto; }
          h1   { color:#7cf; letter-spacing:0.1em; font-size:1.1em; margin-bottom:0; }
          h2   { color:#555; font-size:0.8em; margin-top:1.5em; text-transform:uppercase; }
          .net { padding:0.6em; border:1px solid #333; margin-bottom:0.4em; cursor:pointer; border-radius:4px; }
          .net:hover { border-color:#7cf; color:#7cf; }
          label { font-size:0.8em; color:#888; }
          input { display:block; width:100%; padding:0.5em; margin:0.4em 0 1em; background:#222; color:#eee; border:1px solid #444; font-family:monospace; box-sizing:border-box; border-radius:4px; }
          button { width:100%; padding:0.7em; background:#2a6; color:white; border:none; font-family:monospace; cursor:pointer; letter-spacing:0.05em; border-radius:4px; }
          button:hover { background:#3b7; }
        </style>
        <script>
          function selectNetwork(ssid) {
            document.getElementById('ssid').value = ssid;
            document.getElementById('pass').focus();
          }
        </script>
      </head>
      <body>
        <h1>armação.exp</h1>
        <p style='color:#555; font-size:0.8em'>wifi config</p>
        <h2>redes disponíveis</h2>
    )";

    if (n == 0) {
      html += "<p style='color:#555'>nenhuma rede encontrada</p>";
    } else {
      for (int i = 0; i < n; i++) {
        String s = WiFi.SSID(i);
        int rssi  = WiFi.RSSI(i);
        s.replace("'", "\\'");
        html += "<div class='net' onclick=\"selectNetwork('" + s + "')\">";
        html += s;
        html += "<span style='color:#555; float:right'>" + String(rssi) + " dBm</span>";
        html += "</div>";
      }
    }

    html += R"(
        <h2>configurar rede</h2>
        <form method='POST' action='/save'>
          <label>ssid</label>
          <input id='ssid' name='ssid' type='text' placeholder='nome da rede' required>
          <label>senha</label>
          <input id='pass' name='pass' type='password' placeholder='senha'>
          <button type='submit'>salvar e conectar</button>
        </form>
      </body></html>
    )";

    WiFi.scanDelete();
    WiFi.scanNetworks(true);
    _server.send(200, "text/html", html);
  });

  // ─── POST /save ────────────────────────────────────────────────────────────
  _server.on("/save", HTTP_POST, [this]() {
    _ssid  = _server.arg("ssid");
    _pass  = _server.arg("pass");
    _t0    = millis();
    _state = CONNECTING;

    if (_cbConnecting) _cbConnecting(_ssid.c_str());
    WiFi.disconnect();
    WiFi.begin(_ssid.c_str(), _pass.c_str());

    _server.send(200, "text/html",
      "<meta charset='UTF-8'>"
      "<body style='font-family:monospace;background:#111;color:#eee;padding:1.5em'>"
      "<p style='color:#7cf'>armação.exp</p>"
      "<p>conectando em <strong>" + _ssid + "</strong>...</p>"
      "<p style='color:#555'>aguarde o display confirmar.</p>"
      "</body>"
    );
  });

  // ─── POST /disconnect ──────────────────────────────────────────────────────
  _server.on("/disconnect", HTTP_POST, [this]() {
    WiFi.disconnect();
    _state = AP_IDLE;
    WiFi.scanNetworks(true);
    if (_cbAP) _cbAP(WiFi.softAPIP().toString().c_str());
    _server.send(200, "text/html",
      "<meta charset='UTF-8'>"
      "<meta http-equiv='refresh' content='2;url=/'>"
      "<body style='font-family:monospace;background:#111;color:#eee;padding:1.5em'>"
      "<p style='color:#7cf'>armação.exp</p>"
      "<p style='color:#555'>desconectado. redirecionando...</p>"
      "</body>"
    );
  });
}

// ─── begin ───────────────────────────────────────────────────────────────────
void WifiOTA::begin() {
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(_apSsid, _apPass);

  String ip = WiFi.softAPIP().toString();
  Serial.println("AP: " + ip);

  String saved_ssid, saved_pass;
  if (_carregarWifi(saved_ssid, saved_pass)) {
    Serial.println("WiFi salvo: " + saved_ssid + ", conectando...");
    _ssid  = saved_ssid;
    _pass  = saved_pass;
    _t0    = millis();
    _state = CONNECTING;
    if (_cbConnecting) _cbConnecting(_ssid.c_str());
    WiFi.begin(_ssid.c_str(), _pass.c_str());
  } else {
    WiFi.scanNetworks(true);
    if (_cbAP) _cbAP(ip.c_str());
  }

  _setupRoutes();
  _server.begin();
}

// ─── handle ──────────────────────────────────────────────────────────────────
void WifiOTA::handle() {
  _server.handleClient();
  ArduinoOTA.handle();

  // ─── Monitora clientes no AP ───────────────────────────────────────────────
  int clientes = WiFi.softAPgetStationNum();
  if (clientes != _clientesAnt) {
    _clientesAnt = clientes;
    Serial.printf("Clientes no AP: %d\n", clientes);

    if (_state == AP_IDLE || _state == AP_CLIENT) {
      if (clientes > 0) {
        _state = AP_CLIENT;
        if (_cbClient) _cbClient();
      } else {
        _state = AP_IDLE;
        if (_cbAP) _cbAP(WiFi.softAPIP().toString().c_str());
      }
    }
  }

  // ─── Máquina de estados WiFi ───────────────────────────────────────────────
  switch (_state) {

    case CONNECTING:
      Serial.printf("status: %d, t: %lu\n", WiFi.status(), millis() - _t0);
      if (WiFi.status() == WL_CONNECTED) {
        _salvarWifi(_ssid, _pass);
        _state = CONNECTED;
        ArduinoOTA.setHostname("armacao");
        ArduinoOTA.onProgress([this](unsigned int done, unsigned int total) {
          if (_cbOTAProgress) _cbOTAProgress((int)done, (int)total);
        });
        ArduinoOTA.begin();
        if (_cbConnected) _cbConnected(_ssid.c_str());
        Serial.println("Conectado: " + WiFi.localIP().toString());

      } else if (millis() - _t0 > 15000) {
        WiFi.disconnect();
        _state = CONN_ERROR;
        if (_cbError) _cbError(_ssid.c_str());
      }
      break;

    case CONN_ERROR:
      delay(3000);
      _state = AP_IDLE;
      if (_cbAP) _cbAP(WiFi.softAPIP().toString().c_str());
      break;

    default:
      break;
  }
}

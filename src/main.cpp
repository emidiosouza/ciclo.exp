#include <Arduino.h>
#include "Display.h"
#include "WifiOTA.h"
#include "Screens.h"

constexpr const char* AP_SSID = "armacao";
constexpr const char* AP_PASS = "rosamagalhaes";

Display display;
WifiOTA wifiOTA(AP_SSID, AP_PASS);

// ─── Setup ───────────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  unsigned long t = millis();
  while (!Serial && millis() - t < 3000);

  display.begin();
  screens_init(display, AP_SSID, AP_PASS);
  tela_boot();

  wifiOTA.onAP         (tela_ap);
  wifiOTA.onClient     (tela_cliente);
  wifiOTA.onConnecting (tela_conectando);
  wifiOTA.onConnected  (tela_conectado);
  wifiOTA.onError      (tela_erro);
  wifiOTA.onOTAProgress(tela_ota);
  wifiOTA.begin();
}

// ─── Loop ────────────────────────────────────────────────────────────────────
void loop() {
  wifiOTA.handle();

  // ─── seu app aqui ─────────────────────────────────────────────────────────

}

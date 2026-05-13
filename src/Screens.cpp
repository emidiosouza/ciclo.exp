#include "Screens.h"
#include "icons.h"
#include <WiFi.h>

static Display*    _d;
static const char* _apSsid;
static const char* _apPass;

void screens_init(Display& d, const char* apSsid, const char* apPass) {
  _d      = &d;
  _apSsid = apSsid;
  _apPass = apPass;
}

void tela_boot() {
  _d->clear();
  _d->draw_bitmap(0, 0, 128, 64, F1_logo);
  _d->render();
  delay(2000);
  _d->clear();
  _d->draw_text(0, 10, "armação.exp",  u8g2_font_helvB08_te);
  _d->draw_text(0, 22, "iniciando...", u8g2_font_tom_thumb_4x6_tr);
  _d->render();
}

void tela_ap(const char* ip) {
  Serial.printf("QR wifi: %s\n", QR_WIFI_CONTENT);
  _d->clear();
  _d->draw_text(0, 10, "armação.exp", u8g2_font_helvB08_te);
  _d->draw_text(0, 22, _apSsid,       u8g2_font_tom_thumb_4x6_tr);
  _d->draw_text(0, 29, _apPass,       u8g2_font_tom_thumb_4x6_tr);
  _d->draw_text(0, 42, ip,            u8g2_font_tom_thumb_4x6_tr);
  _d->draw_bitmap(64, 0, 64, 64, wifi_qr_code);
  _d->render();
}

void tela_cliente() {
  Serial.printf("QR config: %s\n", QR_CONFIG_CONTENT);
  _d->clear();
  _d->draw_text(0, 10, "armação.exp", u8g2_font_helvB08_te);
  _d->draw_text(0, 22, "acesse:",     u8g2_font_tom_thumb_4x6_tr);
  _d->draw_text(0, 29, "192.168.4.1", u8g2_font_tom_thumb_4x6_tr);
  _d->draw_bitmap(68, 0, 58, 58, qr_config);
  _d->render();
}

void tela_conectando(const char* ssid) {
  _d->clear();
  _d->draw_text(0, 10, "armação.exp", u8g2_font_helvB08_te);
  _d->draw_text(0, 22, "conectando:", u8g2_font_tom_thumb_4x6_tr);
  _d->draw_text(0, 29, ssid,          u8g2_font_tom_thumb_4x6_tr);
  _d->render();
}

void tela_conectado(const char* ssid) {
  String ip = WiFi.localIP().toString();
  Serial.printf("QR config: %s\n", QR_CONFIG_CONTENT);
  Serial.printf("OTA ip: %s\n", ip.c_str());
  _d->clear();
  _d->draw_text(0, 10, "armação.exp", u8g2_font_helvB08_te);
  _d->draw_text(0, 22, ssid,          u8g2_font_tom_thumb_4x6_tr);
  _d->draw_text(0, 29, ip.c_str(),    u8g2_font_tom_thumb_4x6_tr);
  _d->draw_text(0, 38, "OTA pronto",  u8g2_font_tom_thumb_4x6_tr);
  _d->draw_text(0, 45, "suba o cod.", u8g2_font_tom_thumb_4x6_tr);
  _d->draw_bitmap(64, 0, 58, 58, qr_config);
  _d->render();
}

void tela_erro(const char* ssid) {
  _d->clear();
  _d->draw_text(0, 10, "armação.exp",    u8g2_font_helvB08_te);
  _d->draw_text(0, 22, "erro:",          u8g2_font_tom_thumb_4x6_tr);
  _d->draw_text(0, 29, ssid,             u8g2_font_tom_thumb_4x6_tr);
  _d->draw_text(0, 42, "tente novamente", u8g2_font_tom_thumb_4x6_tr);
  _d->render();
}

void tela_ota(int progresso, int total) {
  int    pct = total > 0 ? (progresso * 100) / total : 0;
  String txt = String(pct) + "%";
  _d->clear();
  _d->draw_text(0, 10, "armação.exp",  u8g2_font_helvB08_te);
  _d->draw_text(0, 22, "atualizando:", u8g2_font_tom_thumb_4x6_tr);
  _d->draw_rect(0, 28, 128, 10);
  _d->fill_rect(1, 29, (126 * pct) / 100, 8);
  _d->draw_text(0, 50, txt.c_str(),   u8g2_font_tom_thumb_4x6_tr);
  _d->render();
}

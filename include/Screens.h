#pragma once
#include "Display.h"

void screens_init(Display& d, const char* apSsid, const char* apPass);

void tela_boot();
void tela_ap(const char* ip);
void tela_cliente();
void tela_conectando(const char* ssid);
void tela_conectado(const char* ssid);
void tela_erro(const char* ssid);
void tela_ota(int progresso, int total);

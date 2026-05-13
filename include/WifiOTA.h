#pragma once
#include <functional>
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <ArduinoOTA.h>

class WifiOTA {
public:
  WifiOTA(const char* apSsid, const char* apPass);

  void onAP          (std::function<void(const char*)> cb) { _cbAP          = cb; }
  void onClient      (std::function<void()>            cb) { _cbClient      = cb; }
  void onConnecting  (std::function<void(const char*)> cb) { _cbConnecting  = cb; }
  void onConnected   (std::function<void(const char*)> cb) { _cbConnected   = cb; }
  void onError       (std::function<void(const char*)> cb) { _cbError       = cb; }
  void onOTAProgress (std::function<void(int,int)>     cb) { _cbOTAProgress = cb; }

  void begin();
  void handle();

private:
  enum State { AP_IDLE, AP_CLIENT, CONNECTING, CONNECTED, CONN_ERROR };

  const char* _apSsid;
  const char* _apPass;

  WebServer   _server{80};
  Preferences _prefs;

  State         _state      = AP_IDLE;
  unsigned long _t0         = 0;
  String        _ssid;
  String        _pass;
  int           _clientesAnt = 0;

  std::function<void(const char*)> _cbAP;
  std::function<void()>            _cbClient;
  std::function<void(const char*)> _cbConnecting;
  std::function<void(const char*)> _cbConnected;
  std::function<void(const char*)> _cbError;
  std::function<void(int,int)>     _cbOTAProgress;

  void _salvarWifi(const String& ssid, const String& pass);
  bool _carregarWifi(String& ssid, String& pass);
  void _setupRoutes();
};

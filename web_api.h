// W .ino:  1) #include "web_api.h"   2) webBegin(); w setup() po WiFi   3) web.handleClient(); w loop()
// Podepnij swoj kod w setLocation() i clearLocation().
#pragma once
#include <WiFi.h>
#include <WebServer.h>

WebServer web(80);

bool setLocation(double lat, double lon) { return false; }  // TODO
bool clearLocation() { return false; }                      // TODO

void reply(int code, const char *msg) { web.send(code, "text/plain; charset=utf-8", msg); }

void webBegin() {
  web.on("/set", []() {
    if (!web.hasArg("lat") || !web.hasArg("lon")) return reply(400, "Brak lat/lon");
    double lat = web.arg("lat").toDouble(), lon = web.arg("lon").toDouble();
    if (lat < -90 || lat > 90 || lon < -180 || lon > 180) return reply(400, "Zle wspolrzedne");
    if (setLocation(lat, lon)) reply(200, "Lokalizacja ustawiona");
    else reply(500, "Nie udalo sie ustawic lokalizacji");
  });
  web.on("/reset", []() {
    if (clearLocation()) reply(200, "Przywrocono");
    else reply(500, "Nie udalo sie przywrocic");
  });
  web.begin();
  Serial.print("IP ESP32: ");
  Serial.println(WiFi.localIP());
}

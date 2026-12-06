// Webinterface for the station list
// must use asynchronous webserver, otherwise playing will be interrupted :)
//
//   GET  /            page (static, from flash)
//   GET  /api/state   {"a":active,"t":"title","s":[{"n":"name","u":"url"},...]}
//   GET  /api/now     {"a":active,"t":"title","e":0|1}    (polled every 5 s, e = stream error)
//   POST /api/play    i=<index>                           play station
//   POST /api/save    i=<index>&n=<name>&u=<url>          change one station (empty = remove)
//   POST /api/order   o=<old index>,<old index>,...       new order of all stations
#include "ESPAsyncWebServer.h"
#include <Preferences.h>

#include "senderconf.h"  //HTML page

// Webserver on port 80
AsyncWebServer serverC(80);

// append text as JSON string (with quotes) to out
void jsonStr(String &out, const char *in) {
  out += '"';
  for (const char *c = in; *c; c++) {
    switch (*c) {
      case '"':  out += "\\\""; break;
      case '\\': out += "\\\\"; break;
      case '\n': out += "\\n";  break;
      case '\r': break;
      case '\t': out += ' ';    break;
      default:
        if ((uint8_t)*c < 0x20) break;   // drop other control chars
        out += *c;
    }
  }
  out += '"';
}

// read parameter from POST body or query string
String webArg(AsyncWebServerRequest *request, const char *name) {
  if (request->hasParam(name, true)) return request->getParam(name, true)->value();
  if (request->hasParam(name))       return request->getParam(name)->value();
  return String();
}

// Webserver-config - called once in 'Setup()'
void setup_senderConfig() {

  serverC.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/html", (const uint8_t *)SENDER_page, strlen(SENDER_page));
  });

  serverC.on("/api/now", HTTP_GET, [](AsyncWebServerRequest *request){
    String j = "{\"a\":";
    j += actStation;
    j += ",\"t\":";
    jsonStr(j, streamTitle);
    j += ",\"e\":";
    j += (streamErrors >= 2) ? 1 : 0;
    j += '}';
    request->send(200, "application/json", j);
  });

  serverC.on("/api/state", HTTP_GET, [](AsyncWebServerRequest *request){
    String j;
    j.reserve(STATIONS * 90 + 200);
    j = "{\"a\":";
    j += actStation;
    j += ",\"t\":";
    jsonStr(j, streamTitle);
    j += ",\"e\":";
    j += (streamErrors >= 2) ? 1 : 0;
    j += ",\"s\":[";
    for (int i = 0; i < STATIONS; i++) {
      if (i) j += ',';
      j += "{\"n\":";
      jsonStr(j, stationlist[i].name);
      j += ",\"u\":";
      jsonStr(j, stationlist[i].url);
      j += '}';
    }
    j += "]}";
    request->send(200, "application/json", j);
  });

  serverC.on("/api/play", HTTP_POST, [](AsyncWebServerRequest *request){
    String a = webArg(request, "i");
    int i = a.toInt();
    if (a.length() == 0 || i < 0 || i >= STATIONS) {
      request->send(400, "text/plain", "Ungültiger Platz");
      return;
    }
    if (!stationlist[i].url[0]) {
      request->send(400, "text/plain", "Dieser Platz ist leer.");
      return;
    }
    // the stream is switched in loop() - calling startUrl() from this
    // webserver callback (other task) is not safe
    pendingStation = i;
    request->send(200, "text/plain", "OK");
  });

  serverC.on("/api/save", HTTP_POST, [](AsyncWebServerRequest *request){
    String a = webArg(request, "i");
    int i = a.toInt();
    String n = webArg(request, "n");
    String u = webArg(request, "u");
    n.trim(); u.trim();
    if (a.length() == 0 || i < 0 || i >= STATIONS) {
      request->send(400, "text/plain", "Ungültiger Platz.");
      return;
    }
    if (u.length() && !u.startsWith("http://")) {
      request->send(400, "text/plain", "Die Adresse muss mit http:// beginnen.");
      return;
    }
    if (n.length() > 99 || u.length() > 99) {
      request->send(400, "text/plain", "Name und Adresse dürfen höchstens 99 Zeichen lang sein.");
      return;
    }
    bool urlChanged = (u != stationlist[i].url);
    strlcpy(stationlist[i].name, n.c_str(), sizeof(stationlist[i].name));
    strlcpy(stationlist[i].url,  u.c_str(), sizeof(stationlist[i].url));

    Preferences sender;
    sender.begin("senderlist", false);
    String key = "n"; key += i + 1;
    sender.putString(key.c_str(), stationlist[i].name);
    key = "u"; key += i + 1;
    sender.putString(key.c_str(), stationlist[i].url);
    sender.end();
    Serial.printf("Station %d saved: %s %s\n", i + 1, stationlist[i].name, stationlist[i].url);

    // restart stream if the playing station got a new address, update display
    if (i == actStation && urlChanged && u.length()) pendingStation = i;
    else if (i == curStation) refreshDisplay = true;
    request->send(200, "text/plain", "OK");
  });

  serverC.on("/api/order", HTTP_POST, [](AsyncWebServerRequest *request){
    // o = comma separated list: new position k gets old station o[k]
    String o = webArg(request, "o");
    int ord[STATIONS];
    bool used[STATIONS] = {false};
    int k = 0, start = 0;
    while (k < STATIONS && start <= (int)o.length()) {
      int c = o.indexOf(',', start);
      if (c < 0) c = o.length();
      String part = o.substring(start, c);
      int v = part.toInt();
      if (part.length() == 0 || v < 0 || v >= STATIONS || used[v]) break;
      used[v] = true;
      ord[k++] = v;
      start = c + 1;
    }
    if (k != STATIONS) {
      request->send(400, "text/plain", "Ungültige Reihenfolge.");
      return;
    }
    Station *old = new Station[STATIONS];
    if (!old) { request->send(500, "text/plain", "Zu wenig Speicher."); return; }
    memcpy(old, stationlist, sizeof(Station) * STATIONS);

    Preferences sender;
    sender.begin("senderlist", false);
    int newAct = actStation, newCur = curStation;
    for (k = 0; k < STATIONS; k++) {
      int v = ord[k];
      if (v == actStation) newAct = k;
      if (v == curStation) newCur = k;
      if (v == k) continue;                       // unchanged position
      stationlist[k] = old[v];
      String key = "n"; key += k + 1;
      sender.putString(key.c_str(), stationlist[k].name);
      key = "u"; key += k + 1;
      sender.putString(key.c_str(), stationlist[k].url);
    }
    sender.end();
    delete[] old;
    actStation = newAct;
    curStation = newCur;
    pref.putUShort("station", actStation);
    refreshDisplay = true;
    Serial.println("Station order changed");
    request->send(200, "text/plain", "OK");
  });

  serverC.onNotFound([](AsyncWebServerRequest *request){
    request->redirect("/");
  });

  // ### activate the above configured webserver
  serverC.begin();
  Serial.println("Webserver ist gestartet");
}

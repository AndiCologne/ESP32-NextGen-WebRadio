/*
 * ESP-Webradio
 * Following Parts:
 * - audio          : streaming and decoding audio data
 * - lcdisplay      : show station data an LCD
 * - rotary         : initialize and handle choosing senders
 * - senderlist     : senderlist by flash-values - or, if not present, by defaults
 * - senderconfig   : asynchronus webinterface to store sendernames und -urls
 *   senderconf.h   : html-template for above
 * - wlanconfig     : seperate program to get WLAN-config per webinterface
 *   wlanconf.h     : html-template for above
 *   
 *   Used libraries (included in their parts): 
 *   - ESPwebRadio  : Preferences.h
 *   - audio        : ESP8266audio (AudioFileSourceICYStream.h, AudioFileSourceBuffer.h, AudioGeneratorMP3.h, AudioOutputI2S.h)
 *   - lcdisplay    : LiquidCrystal_I2C.h
 *   - rotary       : AiEsp32RotaryEncoder.h
 *   - senderconfig : ESPAsyncWebServer.h, Preferences.h
 *   - wlanconfig   : WiFi.h, Preferences.h, ESPAsyncWebServer.h
 */

#include <Preferences.h>
#include "ESPAsyncWebServer.h"   // here, so the auto-generated prototypes know AsyncWebServerRequest

//structure for stationlist
typedef struct {
  char url[100];  //stream url
  char name[100]; //stations name
} Station;

#define STATIONS 20 //number of available stations

//station list (stations can now be modified by webinterface)
Station stationlist[STATIONS];

//instances of prefernces
Preferences pref;
Preferences sender;

//global variables
uint8_t curStation = 0;   //index for current selected station in stationlist
uint8_t actStation = 0;   //index for current station in station list used for streaming 
uint32_t lastchange = 0;  //time of last selection change
volatile int pendingStation = -1; //station chosen via webinterface, handled in loop()
uint8_t streamErrors = 0;        //consecutive stream failures
volatile bool refreshDisplay = false; //station name changed via webinterface
char streamTitle[128] = "";      //current song title from the stream (display + webinterface)


//setup
void setup() {
  Serial.begin(115200);
  delay(1000);
  
  // -------------------
  setup_senderList();
  setup_audio();
  setup_rotary();
  setup_lcdisplay();
  //init WiFi
  Serial.println("Connecting to WiFi");
  while (!makeWLAN()) {
    Serial.println("Cannot connect :(");
    delay(1000);
  }
  Serial.println("Connected");
  setup_senderConfig();
  // -------------------

  //set current station to 0
  curStation = 0;
  //start preferences instance
  pref.begin("radio", false);
  //set current station to saved value if available
  if (pref.isKey("station")) curStation = pref.getUShort("station");
  if (curStation >= STATIONS) curStation = 0;
  rotary_setStation(curStation);
  //set active station to current station 
  //show on display and start streaming
  actStation = curStation;
  showStation();
  startUrl();
}

// main loop
void loop() {
  //stream ended or could not be opened: retry without blocking
  //(first 3 times after 2 s, then every 30 s; never reboot - a wrong URL
  // would otherwise end in an endless reboot loop)
  if (!loop_audio()) {
    static uint32_t lastTry = 0;
    uint32_t wait = (streamErrors < 3) ? 2000 : 30000;
    if (millis() - lastTry >= wait) {
      if (streamErrors < 255) streamErrors++;
      Serial.printf("Stream stopped or failed (%d)\n", streamErrors);
      lastTry = millis();
      startUrl();
      if (streamErrors >= 2) strlcpy(streamTitle, "Sender nicht erreichbar", sizeof(streamTitle));
    }
  }
  //station chosen in webinterface (must be started from loop, not from web callback)
  if (pendingStation >= 0) {
    curStation = actStation = pendingStation;
    pendingStation = -1;
    streamErrors = 0;
    lastchange = 0;
    pref.putUShort("station", curStation);
    rotary_setStation(curStation);
    startUrl();
    showStation();
  }
  if (refreshDisplay) {           //station list changed via webinterface
    refreshDisplay = false;
    rotary_setStation(curStation);
    showStation();
  }
  //read events from rotary encoder
  rotary_loop();
  //song title on display (auto scroll)
  lcd_loop();

}

//library for rotary encoder
#include "AiEsp32RotaryEncoder.h"

//used pins for rotary encoder
#define ROTARY_ENCODER_A_PIN 33
#define ROTARY_ENCODER_B_PIN 32
#define ROTARY_ENCODER_BUTTON_PIN 27   // GPIO27 has an internal pull-up
#define ROTARY_ENCODER_VCC_PIN -1 /* 27 put -1 of Rotary encoder Vcc is connected directly to 3,3V; else you can use declared output pin for powering rotary encoder */

//depending on your encoder - try 1,2 or 4 to get expected behaviour
//#define ROTARY_ENCODER_STEPS 1
//#define ROTARY_ENCODER_STEPS 2
#define ROTARY_ENCODER_STEPS 4

//instance for rotary encoder
AiEsp32RotaryEncoder rotaryEncoder = AiEsp32RotaryEncoder(ROTARY_ENCODER_A_PIN, ROTARY_ENCODER_B_PIN, ROTARY_ENCODER_BUTTON_PIN, ROTARY_ENCODER_VCC_PIN, ROTARY_ENCODER_STEPS, false); // false: KY-040 has its own pull-ups

// to be called in 'loop()'
//handle events from rotary encoder
void rotary_loop()
{
  //dont do anything unless value changed
  if (rotaryEncoder.encoderChanged())
  {
    uint16_t v = rotaryEncoder.readEncoder();
    Serial.printf("Station: %i\n",v);
    //set new currtent station and show its name
    if (v < STATIONS) {
      curStation = v;
      showStation();
      lastchange = millis();
    }
  }
  //if no change happened within 10s set active station as current station
  if ((lastchange > 0) && ((millis()-lastchange) > 10000)){
    curStation = actStation;
    lastchange = 0;
    showStation();
  }
  //react on rotary encoder switch (non-blocking, debounced, active LOW)
  if (buttonClicked() && stationlist[curStation].url[0])   //ignore empty slots
  {
    streamErrors = 0;
    //set current station as active station and start streaming
    actStation = curStation;
    lastchange = 0;
    Serial.printf("Active station %s\n",stationlist[actStation].name);
    pref.putUShort("station",curStation);
    startUrl();
    //call show station to display the speaker symbol
    showStation();
  }
}

//returns true once when the button is released after a press of >= 30 ms
bool buttonClicked()
{
  static bool pressed = false;
  static uint32_t since = 0;
  bool down = (digitalRead(ROTARY_ENCODER_BUTTON_PIN) == LOW);
  uint32_t now = millis();
  if (down && !pressed) {
    if (since == 0) since = now;
    else if (now - since >= 30) { pressed = true; Serial.println("Button pressed"); }
  } else if (!down) {
    since = 0;
    if (pressed) { pressed = false; return true; }
  }
  return false;
}

//interrupt handling for rotary encoder
void IRAM_ATTR readEncoderISR()
{
  rotaryEncoder.readEncoder_ISR();
}

//set encoder position (e.g. after station was changed by webinterface)
void rotary_setStation(uint8_t v)
{
  rotaryEncoder.setEncoderValue(v);
}

// to be called in 'setup()'
void setup_rotary()
{
  //start rotary encoder instance
  rotaryEncoder.begin();
  rotaryEncoder.setup(readEncoderISR);
  rotaryEncoder.setBoundaries(0, STATIONS - 1, true); //minValue, maxValue, circleValues true|false (when max go to min and vice versa)
  rotaryEncoder.disableAcceleration();  
  pinMode(ROTARY_ENCODER_BUTTON_PIN, INPUT_PULLUP);
}

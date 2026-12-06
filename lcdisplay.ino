//library for LCD display
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

//instance for LCD display (16 chars, 2 lines)
//the I2C address is detected automatically (PCF8574: 0x27, PCF8574A: 0x3F)
LiquidCrystal_I2C *lcd = NULL;

//Special character to show a speaker icon for current station
uint8_t speaker[8]  = {0x3,0x5,0x19,0x11,0x19,0x5,0x3};

//song title scrolling in line 2
#define SCROLL_MS   400        //scroll speed (ms per character)
#define SCROLL_HOLD 2000       //pause at the start of the title
String lcdTitle = "";          //title converted to LCD charset
char shownTitle[128] = "";     //title currently on display (to detect changes)
bool titleMode = false;        //line 2 shows the scrolling title
int scrollPos = 0;
uint32_t lastScroll = 0;

//convert UTF-8 text to the HD44780 character set (ROM A00)
//a/o/u umlauts and sharp s exist in the ROM, other special chars -> '?'
String lcdText(const char *in) {
  String o;
  const uint8_t *p = (const uint8_t *)in;
  while (*p) {
    if (*p < 0x80) { o += (char)*p++; continue; }
    if (*p == 0xC3 && p[1]) {
      switch (p[1]) {
        case 0xA4: case 0x84: o += (char)0xE1; break;   // ä Ä
        case 0xB6: case 0x96: o += (char)0xEF; break;   // ö Ö
        case 0xBC: case 0x9C: o += (char)0xF5; break;   // ü Ü
        case 0x9F:            o += (char)0xE2; break;   // ß
        case 0xA9: case 0xA8: case 0xAA: o += 'e'; break; // é è ê
        case 0xA1: case 0xA0: case 0xA2: o += 'a'; break; // á à â
        default: o += '?';
      }
      p += 2;
      continue;
    }
    // other multibyte sequence: skip it completely
    p++;
    while ((*p & 0xC0) == 0x80) p++;
    o += '?';
  }
  return o;
}

//search I2C bus (SDA = GPIO21, SCL = GPIO22) for the display
uint8_t findLcdAddress() {
  Wire.begin();
  uint8_t found = 0;
  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      Serial.printf("I2C device found at 0x%02X\n", a);
      if (!found && ((a >= 0x20 && a <= 0x27) || (a >= 0x38 && a <= 0x3F))) found = a;
    }
  }
  if (!found) {
    Serial.println("WARNING: no LCD found on I2C bus - check SDA(21)/SCL(22)/VCC/GND");
    found = 0x27;
  }
  return found;
}

//show two lines of text (e.g. status messages)
void lcd_message(const char *line1, const char *line2) {
  titleMode = false;
  lcd->clear();
  lcd->setCursor(0,0);
  lcd->print(lcdText(line1));
  lcd->setCursor(0,1);
  lcd->print(lcdText(line2));
}

//write 16 characters of the title to line 2, starting at scrollPos
void drawTitle() {
  String line;
  int len = lcdTitle.length();
  if (len <= 16) {
    line = lcdTitle;
    while (line.length() < 16) line += ' ';
  } else {
    String loop = lcdTitle + "   ";        //gap before the title starts again
    int l = loop.length();
    for (int i = 0; i < 16; i++) line += loop.charAt((scrollPos + i) % l);
  }
  lcd->setCursor(0,1);
  lcd->print(line);
}

//show name of current station on LCD display
//show the speaker symbol in front if current station = active station
//line 2: song title (scrolling) if the active station is shown and a title is known
void showStation() {
  int loff=0;
  lcd->clear();
  if (curStation == actStation) {
    lcd->home();
    lcd->print(char(1));
    loff=2;
  }
  lcd->setCursor(loff,0);
  lcd->print(curStation+1);
  lcd->print(":");
  int col = loff + ((curStation > 8) ? 3 : 2);   //column after "n:"
  String name = lcdText(stationlist[curStation].name);
  if (!stationlist[curStation].url[0]) name = "(leer)";

  strlcpy(shownTitle, streamTitle, sizeof(shownTitle));
  titleMode = (curStation == actStation) && shownTitle[0];

  if (titleMode) {
    //line 1: station name (cut), line 2: title
    lcd->print(name.substring(0, 16 - col));
    lcdTitle = lcdText(shownTitle);
    scrollPos = 0;
    lastScroll = millis() + SCROLL_HOLD;
    drawTitle();
  } else if ((int)name.length() <= 16 - col) {
    lcd->print(name);
  } else {
    int p = name.lastIndexOf(' ', 16 - col); //if name does not fit, split line on space
    if (p <= 0) p = 16 - col;                //no space -> hard split
    lcd->print(name.substring(0,p));
    lcd->setCursor(0,1);
    if (name.charAt(p) == ' ') p++;
    lcd->print(name.substring(p,p+16));
  }
}

// to be called in 'loop()': new title -> redraw, long title -> scroll
void lcd_loop()
{
  if (curStation != actStation) return;            //user is browsing stations
  if (strcmp(shownTitle, streamTitle) != 0) {      //title changed (or cleared)
    showStation();
    return;
  }
  if (!titleMode || lcdTitle.length() <= 16) return;
  if ((int32_t)(millis() - lastScroll) < SCROLL_MS) return;
  lastScroll = millis();
  scrollPos = (scrollPos + 1) % (lcdTitle.length() + 3);
  if (scrollPos == 0) lastScroll = millis() + SCROLL_HOLD;   //pause at start
  drawTitle();
}


// to be called in 'setup()'
void setup_lcdisplay()
{
  //init the LCD display
  lcd = new LiquidCrystal_I2C(findLcdAddress(),16,2);
  lcd->init();
  lcd->backlight();
  lcd->createChar(1, speaker);
  lcd->clear();
  lcd->home();
  lcd->setCursor(4,0);
  lcd->print("WLAN");  // display shows 'WLAN' until radio ist connected and playing
}

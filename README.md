# ESP32-NextGen-WebRadio

Ein Internetradio mit ESP32, LCD-Anzeige und Drehgeber, mit Akku betrieben und im eigenen Gehäuse. Gesteuert wird es am Gerät oder per Webinterface im Browser.

> **Basiert auf dem Projekt „Internet-Radio mit dem ESP32“ von Gerald Lechner**
> (AZ-Delivery Blog, März 2022):
> https://www.az-delivery.de/blogs/azdelivery-blog-fur-arduino-und-raspberry-pi/internet-radio-mit-dem-esp32
>
> Die Aufteilung in Module mit Web-Senderliste und WLAN-Einrichtung stammt aus einer Erweiterung aus der Community. Laut Update-Hinweis im Blogbeitrag kommt sie von Andreas Schröder *(noch zu prüfen)*.
> Vielen Dank an beide! Der unveränderte Ausgangsstand liegt in [`original_2022/`](original_2022/).

## Funktionen

- Abspielen von MP3-Streams (http) über den internen DAC des ESP32 (GPIO25/26)
- **LCD 16×2:** Sendername und **Songtitel als Lauftext**, Umlaute werden richtig angezeigt
- **Drehgeber:** Sender auswählen, durch Drücken umschalten
- **Webinterface** im Stil der Apple Human Interface Guidelines mit Hell-/Dunkelmodus:
  - aktueller Sender und Songtitel
  - Antippen spielt einen Sender sofort
  - **Sendersuche** im freien Verzeichnis [radio-browser.info](https://www.radio-browser.info)
  - Sender bearbeiten, entfernen und **per Drag & Drop umsortieren**
- WLAN-Einrichtung über einen eigenen Access Point „WEBRADIO“ (http://192.168.4.1)
- 20 Senderplätze, gespeichert im Flash (NVS)
- Bricht ein Stream ab, verbindet sich das Radio neu, ohne Neustart-Schleife. Wenn ein Sender nicht erreichbar ist, wird das angezeigt.

## Verbesserungen gegenüber dem Original

| Bereich | Änderung |
|---|---|
| Kompatibilität | Läuft mit ESP32-Core 3.x und aktuellen Bibliotheken (ESP8266Audio 2.4, ESPAsyncWebServer 3.x) |
| Stabilität | Absturz durch Stream-Metadaten behoben. Keine Neustart-Schleife bei toten Sendern. Speicherbedarf reduziert |
| Klang | Eigene DAC-Ausgabe (`AudioOutputDACMono.h`): großer DMA-Puffer, 2-fach-Oversampling, Noise-Shaping 2. Ordnung, nicht blockierend |
| Bedienung | Drehgeber und Taster reagieren auch während der Wiedergabe. Der Taster liegt jetzt an GPIO27 mit internem Pull-up |
| Display | I²C-Adresse wird automatisch erkannt, Songtitel läuft als Lauftext |
| Webinterface | Komplett neu: JSON-API, Sendersuche, Drag & Drop |
| Senderliste | Veraltete Stream-Adressen aktualisiert |

## Hardware

- ESP32 DevKit (WROOM-32, 38 Pins)
- LCD 16×2 mit I²C-Adapter (PCF8574)
- Drehgeber KY-040
- Verstärker PAM8403 mit Lautstärke-Poti und Schalter, 2 Lautsprecher 4–8 Ω
- LiPo-Akku 3,7 V, Laderegler TP4056, Step-Up MT3608 (auf 5,2 V eingestellt)
- Widerstände 2 × 22 kΩ, 2 × 4,7 kΩ, Kondensatoren 2 × 3,3 nF, 1000 µF/10 V (plus Entstör-Kondensatoren, siehe Plan)
- Lochrasterplatine 50 × 70 mm

| Plan | Datei |
|---|---|
| Stromlaufplan mit Entstörmaßnahmen | [`Stromlaufplan.png`](Stromlaufplan.png) / [`.svg`](Stromlaufplan.svg) |
| Bestückungs- und Verdrahtungsplan der Lochrasterplatine | [`Lochraster.png`](Lochraster.png) / [`.svg`](Lochraster.svg) |

Beide Pläne werden von Skripten in [`tools/`](tools/) erzeugt. `tools/lochraster.py` prüft dabei alle Verbindungen der Lochrasterplatine automatisch gegen die Soll-Netzliste.

### Pinbelegung

| Funktion | ESP32-Pin |
|---|---|
| LCD SDA / SCL | GPIO21 / GPIO22 |
| Drehgeber CLK / DT / SW | GPIO32 / GPIO33 / GPIO27 |
| Audio links / rechts | GPIO26 / GPIO25 (über Teiler 22k/4,7k und 3,3 nF) |
| Versorgung | 5V-Pin (über den Schalter am Lautstärke-Poti) |

## Software bauen

Benötigt werden der ESP32-Core 3.x und die Bibliotheken *ESP8266Audio*, *LiquidCrystal I2C*, *Ai Esp32 Rotary Encoder*, *ESP Async WebServer* und *Async TCP*.

Den Ordner beim Klonen **`ESPwebRadio`** nennen, weil Arduino verlangt, dass der Ordnername zur Haupt-`.ino` passt:

```bash
git clone https://github.com/AndiCologne/ESP32-NextGen-WebRadio.git ESPwebRadio
cd ESPwebRadio
arduino-cli compile --fqbn esp32:esp32:esp32:PartitionScheme=huge_app --upload -p /dev/ttyUSB0 .
```

In der Arduino IDE: Board „ESP32 Dev Module“, Partition Scheme „Huge APP (3MB No OTA)“.

## Inbetriebnahme

1. Beim ersten Start mit dem WLAN **WEBRADIO** verbinden und http://192.168.4.1 öffnen.
2. WLAN-Name und Passwort eintragen. Das Radio startet neu und zeigt seine IP-Adresse auf dem Display.
3. Diese IP-Adresse im Browser öffnen, dort Sender suchen, abspielen und sortieren.

## Bekannte Grenzen

- Der interne DAC hat nur 8 Bit. Ein leises Grundrauschen bleibt. Ein I²S-DAC wie der PCM5102A wäre der nächste Schritt.
- Nur http-Streams. Die Sendersuche stellt https-Adressen automatisch auf http um, was bei den meisten großen Sendern funktioniert.
- Nur MP3. AAC-Streams werden nicht unterstützt.

## Lizenz

Noch offen. Der Originalcode wurde ohne ausdrückliche Lizenzangabe veröffentlicht. Vor einer öffentlichen Freigabe muss das geklärt werden.

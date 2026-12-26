# ChaosUhr 2.1.0-beta.3 auf Wemos D1 mini und ESP32-WROOM-32 testen

## Matrix einrichten

Die bisherige 20×15-Anzeige bleibt voreingestellt. Für eine andere Matrix in
**System → Matrixgröße & Module** die Maße und die Reihenfolge der Datenkette
wählen. Für zwei nebeneinander liegende 16×16-Module mit 512 LEDs
insgesamt zunächst 32×16 auswählen, das betroffene Modul anhand seiner LED-Nummern
bestimmen und das Bild um 90° oder 270° drehen. Die Vorschau zeigt die Eingabe.
Speichern löst bei einer Änderung einen Neustart aus. Den Datenpin und die
Verdrahtung innerhalb der Module separat speichern. Das Dateisystem muss dafür
eingerichtet sein. Eine Initialisierung löscht vorhandene LittleFS-Daten.

Beide Boards verwenden die bisherige 20×15-Zeichenfläche für Uhr und Animationen.
Die physische Ausgabe unterstützt 8 bis 32 Pixel je Achse und maximal 512
WS2812B/GRB-LEDs. Geometrie und LED-Pin gehören nicht ins Einstellungsbackup.

## Nach einem Neustart angemeldet bleiben

Nach Änderungen an Matrixgröße, Modulen, LED-Pin oder einem erfolgreichen OTA kann
sich derselbe Browser nach dem automatischen Neustart einmal wieder verbinden.
Die Uhr gibt ein neues HttpOnly-Sitzungscookie und einen neuen CSRF-Token aus.
Die Meldung lautet „Du bist nach dem Neustart weiterhin angemeldet.“

Beide Firmwarestände müssen die Funktion kennen. Beim ersten Update von einer
älteren Firmware auf 2.1.0-beta.3 ist daher noch einmal das Admin-Passwort nötig. Bei Stromverlust,
Absturz, Werksreset, Logout oder mehr als zwei Minuten Wartezeit erscheint wieder
die Anmeldung. Die 30 Minuten Inaktivität laufen auch während des Neustarts weiter.
Adresse und Browserprofil müssen gleich bleiben.

Der ESP32 verwendet für die einmalige Übergabe NVS, der Wemos den flüchtigen
RTC-Bereich ab Byte 208. Der Eintrag enthält den Fingerabdruck des Sitzungscookies, eine Kennung des bestehenden
Admin-Zugangs und die RTC-Zeit. Beim Start wird der Eintrag vor jeder Verwendung
entfernt. Für die Wiederaufnahme braucht der Browser sein bisheriges Cookie. Die
Übergabe funktioniert auch mit uninitialisiertem LittleFS. Passwörter und
verwendbare Sitzungstokens werden dabei nicht im Flash abgelegt. Im lokalen
HTTP-Netz gelten weiterhin die bekannten Grenzen ohne TLS.

## Setup-WLAN-Code per USB ablesen

1. Board per USB anschließen und den seriellen Monitor öffnen. **115200 Baud**
   und **Newline/LF** einstellen. Falls ein Webflasher den Port belegt, dort trennen.
2. Beim Start des Erstsetup-WLANs erscheinen `CHAOS SETUP WLAN …` und
   `CHAOS SETUP CODE …`. Wurde die Ausgabe verpasst, `CODE` senden.
3. Mit dem angezeigten WLAN und dem zwölfstelligen Code verbinden.
   `http://192.168.4.1/` öffnen und das eigene Admin-Passwort wählen.

Die serielle Ausgabe gilt für das aktive Erstsetup vor eingerichteter
Admin-Anmeldung. `CODE` ist nur in den ersten fünf Minuten verfügbar.
`CHAOS SETUP CLOSED` bedeutet, dass die Abfrage gesperrt ist. WLAN-Passwort des
Heimnetzes und Admin-Passwort erscheinen nie in der Konsole. Der bisherige
`SETUP`-Befehl wird weiterhin unterstützt. Konsolenausschnitte mit dem Setup-Code
sollten privat bleiben.

## Testdateien

- **Wemos** verwendet die Datei mit der Endung `-esp8266.bin`.
- **ESP32 OTA** verwendet die Endung `-esp32-ota.bin`. Für beide OTA-Dateien
  muss die vorhandene Partitionierung zum jeweiligen ChaosUhr-Build passen.
- **Factory** für komplette ESP32-USB-Neuinstallation ab **0x0**. Sie überschreibt
  vorhandene Einstellungen und darf nicht im OTA-Formular verwendet werden.

## Teststatus

| PlatformIO-Profil | OTA-Datei (Byte) | Reserve bis zum OTA-Limit (Byte) | Statisches RAM (Byte) |
| --- | ---: | ---: | ---: |
| `d1_mini_public` | 685.440 | 359.024 | 54.868 von 81.920 |
| `esp32dev_public` | 1.948.672 | 17.408 | 68.396 von 327.680 |

Beide Builds bestanden die OTA-Prüfung. Die Validatoren lehnten das jeweils
andere Board, die Factory-Datei, manipulierte oder verkürzte Dateien und eine
falsche Prüfsumme ab. Auf dem ESP32 bleiben sektorgenau 16.384 Byte frei.
Das 4-MiB-Factory-Abbild wurde gegen Bootloader, Partitionstabelle, boot_app0
und Anwendung an den Offsets 0x1000, 0x8000, 0xe000 und 0x10000 geprüft.

90 Host-Testgruppen bestanden. Vier Firefox-Durchläufe gegen lokale Testserver
prüften für beide Plattformen die Rückkehr zur gespeicherten Matrixkonfiguration
mit Cookie-Wechsel sowie den Rückfall auf die Passwortabfrage.

Auf beiden Boards fehlen noch Praxistests für USB-Ausgabe und Sperre nach fünf Minuten,
Neustart nach einer Matrixänderung, Anzeige mit 512 LEDs bei aktivem WLAN und MQTT,
OTA zwischen zwei kompatiblen Firmwareständen und Passwortabfrage nach Stromtrennung.
Auf dem Wemos zusätzlich die Stackreserve und WLAN-Stabilität bei 512 LEDs prüfen.

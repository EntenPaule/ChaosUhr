# ChaosUhr 2.1.0-beta.1 – einstellbare Matrixgröße für ESP32-WROOM-32

Ausgang: freigegebene 2.0.12-beta.3, Dokumentationsstand `969d273`.
Dieses neue Pre-Release wird ausdrücklich nur für den klassischen ESP32-WROOM-32
mit 4 MiB Flash gebaut. Kein Wemos-Firmwarebuild. Wemos-Preview bleibt Beta.3,
beide Stable-Kanäle und Latest bleiben 2.0.11. Veröffentlichung von Pre-Release,
OTA/Factory/Prüfsummen und Aktivierung ausschließlich des ESP32-Preview-Kanals
wurden vom Nutzer ausdrücklich freigegeben. Keine Gerätezugriffe.

## Bedienung

Unter **System → Matrixgröße & Module (ESP32)**:

1. Vorlage wählen oder Gesamtbreite und Gesamthöhe eingeben. Je Achse 8–32,
   insgesamt höchstens **512 LEDs**. 32×32 ist damit nicht zugelassen.
2. Größe eines einzelnen Moduls eintragen. Alle Module müssen gleich groß sein
   und die Gesamtfläche ohne Rest ausfüllen.
3. Erstes Modul, zeilen-/spaltenweise Modulreihenfolge, Modul-Zickzack und
   gegebenenfalls jedes zweite Modul um 180° gedreht einstellen.
4. **Matrixverdrahtung** darunter beschreibt die Pixelreihenfolge innerhalb
   jedes Moduls: Start-Ecke, Zeilen/Spalten, Zickzack. Separat speichern.
5. In der nummerierten Vorschau sind die erste LED grün und die letzte rot.
   Vorschau/ungespeicherte Eingaben bleiben beim Bereichswechsel erhalten.
   „Aktiv“ zeigt weiterhin die tatsächlich laufende Konfiguration.
6. „Matrixgröße & Module speichern“ bestätigen. Nur bei Änderung folgt ein
   Neustart; nach Erreichbarkeit lädt die Seite automatisch neu. Danach erneut
   anmelden. Die neue LED-Anzahl wird erst beim Booten an FastLED übergeben.

Vorlagen:

| Gesamtfläche, ausdrücklich Breite × Höhe | Module |
| --- | --- |
| 20 × 15 (bisherige Uhr) | ein Modul 20 × 15 |
| 32 × 16 | zwei Module 16 × 16 nebeneinander |
| 32 × 16 | zwei Module 32 × 8 übereinander |
| 16 × 32 | zwei Module 16 × 16 übereinander |

Die [angefragte Rahmenbeschreibung](https://makerworld.com/en/models/135943)
nennt zwei 16×16- oder zwei 8×32-Module und insgesamt 512 LEDs. Ihre konkrete
Verdrahtung/DIN-Lage muss am Gerät zur gewählten Konfiguration passen. Geprüft
wird hier der bestehende **WS2812B/GRB-Eindraht-Ausgabepfad**. Kein neuer
HUB75- oder RGBW-Treiber. Standard-Datenpin bleibt GPIO32, auswählbar wie bisher.
Der Build setzt 4 MiB Flash voraus; andere ESP32-Familien wie S3/C3 sind damit
nicht automatisch unterstützt.

## Darstellung und Kompatibilität

Die bisherige **logische 20×15-Zeichenfläche bleibt erhalten**. Uhr, Datum,
Wetter, Sensoren, prozedurale Effekte, Originalbilder und hochgeladene `.chaos`-
Animationen werden erst bei der Ausgabe auf die physische Fläche projiziert.
Es entstehen dadurch keine zusätzlichen nativen Bilddetails oder längeren
Textzeilen. Auswahl:

- **Fläche ausfüllen:** nächste Pixelnachbarn, ganze Fläche genutzt; kann das
  Seitenverhältnis verändern.
- **Seitenverhältnis erhalten:** zentrierte Darstellung mit schwarzen Rändern.

20×15 mit einem Modul bleibt bei allen 16 bisherigen Verdrahtungsvarianten
bytegleich. Originalbilder, Bildfolgen/Zeiten und `.chaos`-Format werden nicht
neu interpretiert oder ersetzt. Native 32×16-Animationsdateien sind nicht Teil
dieser Version; vorhandene 20×15-Dateien funktionieren über die Ausgabeanpassung.
Keine Änderung an MQTT-Empfang/-Topics, Wetterbildern, Nachtprioritäten,
Helligkeitssteuerung, Admin-Sitzungen oder OTA-Validatoren.
Die bestehende geschätzte Software-Strombegrenzung 5 V/1500 mA und Helligkeitskappe
bleiben erhalten; eine größere Fläche kann dadurch dunkler erscheinen.
Die Matrix braucht eine passende separate 5-V-Versorgung und gemeinsame Masse;
die 512 LEDs werden nicht über den ESP32-/USB-Anschluss versorgt.

## Speicherung und Fehlerverhalten

`/matrix-geometry.bin`, getrennte versionierte 20-Byte-LittleFS-Datei mit
Prüfsumme, Tempdatei, vollständigem Rücklesen und atomarer Umbenennung.
Keine EEPROM-/Credentials-/MQTT-/Partitionsänderung und kein automatisches
Formatieren. Fehlende Datei: bisheriges 20×15 ohne Boot-Schreibzugriff.
Ungültige Datei: sicherer 20×15-Standard und neuer permanenter Fehler **FS-028**.
Fehlgeschlagener Schreib-/Prüf-/Renamevorgang erhält die vorherige Datei und
aktive Geometrie, ohne Neustart. Unverändertes Speichern schreibt/bootet nicht.

Die aktiven Ausgabeparameter ändern sich erst nach erfolgreichem Speichern und
Neustart. Geschützte GET/POST-API `/api/matrix` mit bestehender Cookie-Session,
CSRF-/Origin-/Host-Policy, strikter Feldanzahl sowie Werte-/Duplikat-/NUL-Prüfung.
`/api/status` enthält ergänzend Fähigkeit und aktive physische Maße.

Matrixhardware bleibt wie der Datenpin außerhalb des Einstellungsexports;
Backupformat 4 und Import 1–4 bleiben unverändert. **Matrixmaße vor Updates
separat notieren.** Bewusstes LittleFS-Initialisieren oder Werksreset löscht auch
diese Konfiguration. Danach gilt bei Neustart wieder 20×15; niemals automatisch
formatieren, um ein Konfigurationsproblem zu lösen.

## Prüfung und Ressourcen

- 5120 getestete Layout-/Projektionskombinationen: Hoch-/Querformat,
  16×16-/32×8-Module und asymmetrische Anordnung; alle Verdrahtungen,
  Modulreihenfolgen, Drehung und Skalierungsarten. Jede LED genau einmal,
  keine Lücken/Doppelungen oder Zugriffe außerhalb der Puffer. Alte 20×15-Ausgabe
  bytegleich, einschließlich Wirkung der bisherigen Verdrahtung.
- Hosttests für Speicherfaults, unterbrochene Dateien, jedes veränderte Dateibyte,
  keine Formatierung oder Löschung anderer Daten. Tatsächlicher API-Handler mit
  gültiger/ungültiger Anmeldung/CSRF, falschen Maßen, Duplikaten, NUL und
  fehlgeschlagener Speicherung; alte aktive Konfiguration bis Neustart erhalten.
- GUI-Regression: Vorlagen, nummerierte Verkabelung, ungültige Maße/1024 LEDs,
  keine Schreibzugriffe durch Eingabe, aktive Werte gegenüber Entwurf,
  explizites Speichern und zentrale Diagnose.
- Gesamte Hostsuite mit beiden Parser-/Plattformadaptern: **88 PASS-Gruppen**.
  Hostadaptertests sind keine Wemos-/ESP32-Hardwaretests und kein Wemos-Build.
- Echte Firefox-Prüfung nur gegen Loopback-Mocks: Desktop/Mobil,
  Canvas/Vorlagen/Navigation, Speichern, simulierte Nichterreichbarkeit,
  automatischer Seitenneuladevorgang, erneute Anmeldung, neue aktive Geometrie.
- Frischer ESP32-WROOM-Build; finale Beta-Kennung und gzip-Ressourcen erneut
  kompiliert. Tatsächliche BIN-Größe, RAM, freie OTA-Reserve und SHA stehen in
  `BUILD_INFO_2.1.0-beta.1.json` und `SHA256SUMS.txt` des Testpakets.
- OTA-Validator auf echten BINs mit Mutation/Kürzung/falscher SHA,
  ESP8266-Gegenchip und Factory-Ablehnung. Factory-Komponenten und Offsets aus
  tatsächlichen PlatformIO-Metadaten, Partitionstabelle CSV/bin/MD5 und FF-Bereiche.
- Quell-/BIN-/Paketprüfung auf bekannte lokale Geheimnisse und Tokenmuster.
  ZIP-CRC/Bytegleichheit/Prüfsummen; keine Privatdateien in Quellen oder Commits.

[Desktop-Vorschau](previews/2.1.0-beta.1/matrix-static-1200.png) ·
[Smartphone-Vorschau](previews/2.1.0-beta.1/matrix-static-390.png).

## Installation und erforderlicher Hardwaretest

- Laufende passende ESP32-Uhr: ausschließlich **ESP32-OTA-BIN** verwenden,
  vorher Einstellungen/Animationen sichern und Matrixkonfiguration notieren.
- Neues ESP32-WROOM-32 mit 4 MiB: **Factory-BIN bei 0x0** ist eine destruktive
  vollständige USB-Neuinstallation und überschreibt sämtliche gespeicherten
  Daten. Niemals Factory über OTA. Keinen kompletten Gerätedump weitergeben.
- USB-Setup ohne Matrix unverändert über `scripts/esp32_usb_setup.py`; Firmware
  und aktuelles Helper-Skript verwenden. Keine automatische LittleFS-Formatierung.
- Am echten Board zuerst DIN-Pin/GRB, erste/letzte LED, Modulreihenfolge und
  tatsächliche 512-LED-Ansteuerung bestätigen. Danach Uhr/Datum/Wetter/Sensoren,
  alle Effekte und Uploads, Nacht-AUS/MQTT-Helligkeit und Strombegrenzung testen.
- Speicherung, Neustart und komplette Stromtrennung mit wiederhergestellten
  Matrix-/WLAN-/MQTT-Einstellungen prüfen. Fehlerfälle nicht pauschal als
  Hardwareerfolg behandeln. GPIO0/BOOT-Geste und USB-Setup separat bestätigen.
- Beide realen OTA-Slots, erneute Anmeldung/Update-Neustart und Langzeitbetrieb
  mit 512 LEDs prüfen. Tatsächlicher Laufzeit-Heap, Stack, Temperatur und
  Versorgung wurden nicht gemessen.

**Keine physische Hardwareprüfung dieser Version wurde durchgeführt.**
Keine automatische Geräteinstallation. Die erste Installation nutzt noch die
bisher auf dem Gerät vorhandene Updateoberfläche. Wemos-Preview und beide
Stable-Kanäle bleiben unverändert.

[Veröffentlichtes Pre-Release und öffentliche Prüfergebnisse](VEROEFFENTLICHUNG_2_1_0_BETA_1.md).

Bei einer fabrikneuen 16×32-/32×16-Installation ist zunächst die kompatible
20×15-Standardkonfiguration aktiv. Der Setupcode auf der anders verdrahteten
Matrix kann dabei verzerrt sein. Für diese Ersteinrichtung den vorhandenen
USB-Setup-Helper verwenden, Admin/WLAN einrichten, LittleFS bewusst initialisieren
und danach die tatsächliche Matrixgröße/Module in der GUI speichern. Kein
automatisches Formatieren und keine offen zugängliche Einrichtung ergänzen.

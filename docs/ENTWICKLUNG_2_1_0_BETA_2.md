# Lokaler Abschluss 2.1.0-beta.2 – ESP32-Moduldrehung

Basis: `7721923` auf `dev/2.1.0-matrix` (veröffentlichte Beta.1 plus zwei lokale Planungsnotizen).
Auftrag: zwei gegeneinander um 90° montierte 16×16-Module unabhängig drehen.
Kein Push, Tag, Release, Updatekanalwechsel, Gerätezugriff oder Wemos-Build.

## Umsetzung

- `include/matrix_geometry.h`: pro Datenkettenmodul zwei Bits für 0°/90°/180°/270°,
  maximal 128 zusätzliche RAM-Bytes, keine Allokation pro Bild. Rechteckige Module
  vertauschen bei 90°/270° ihre lokalen Indexachsen. Die bisherige alternierende
  180°-Drehung wird addiert; alte 20×15-Zuordnungen bleiben bytegleich.
- `include/matrix_storage.h`: 148-Byte-Format 2, geprüftes atomisches Speichern.
  Alte 20-Byte-Dateien werden schreibfrei gelesen. Alte Firmware kennt Format 2
  nicht; manuelles Downgrade führt zu FS-028/Standardgeometrie, siehe Anleitung.
- `include/matrix_api.h`: zusätzliches streng geprüftes Feld `rotations` mit
  exakt einer Ziffer 0–3 je Modul. Bestehende Neun-Feld-Anfragen bleiben möglich;
  bei unveränderten Modulmaßen bleiben individuelle Drehungen dabei erhalten.
  Geänderte Modulmaße ohne Rotationsfeld setzen Drehungen auf 0.
  Authentifizierung, Origin und CSRF unverändert; Aktivierung erst beim Neustart.
- `include/matrix_ui.h`, `src/main.cpp`: Modulwahl mit LED-Bereich, separate
  Drehwinkel, sofortige Vorschau und explizites gemeinsames Speichern.
  Beschriftung beschreibt Bilddrehung im Uhrzeigersinn von vorne betrachtet.
- Firmwareversion und Webcachekennungen einheitlich 2.1.0-beta.2; Webressourcen neu komprimiert.

Unverändert: LED-Pinfreigaben, logische 20×15-Inhalte, Animationen, Wetter/MQTT,
Nachtmodus/Helligkeit, EEPROM/Credentials, Backup 4, Partitionen und Stromlimit.
Geplante achtstellige Einrichtungscodes, Webflasher und Speicherhinweis auf der
Übersicht sind ausdrücklich nicht umgesetzt.

## Automatisierte Nachweise

- Gesamte Hosttestsuite: **88 PASS-Gruppen** mit ESP32-Adaptern sowie bestehenden
  Wemos-Hostadaptern (kein Wemos-Firmwarebuild).
- 5120 bisherige Geometrie-/Projektionsfälle plus 512 zusätzliche Kombinationen
  individueller Drehungen, rechteckiger Module, Verdrahtungen und 180°-Option.
  Unabhängige Eckindex-Referenzen für alle vier Winkel; maximale 512 Einzelmodule;
  Grenzen, Eindeutigkeit, Pufferwächter und alte 20×15-Identität.
- Speicherung: echtes Format-1-Fixture, schreibfreies Laden/No-op, Format-2-Roundtrip,
  jede beschädigte Dateiposition, fehlgeschlagene Schreib-/Readback-/Rename-Schritte,
  Erhalt anderer Dateien, kein Formatieren.
- Tatsächliche API: Schutzmechanismen, Rotation nach simuliertem Boot,
  ungültige Länge/Ziffer/NUL/Duplikate, 512 Rotationswerte und alte Anfragen.
- Tatsächlicher Firefox: Desktop dunkel, Smartphone hell, Rotation/Vorschau,
  Navigation, simuliertes Speichern/Neustart/Relogin und Wiederladen des Winkels.
  Alle drei Szenarien bestanden; ausschließlich Loopback-Mocks.
- Finaler PlatformIO-Build `esp32dev_public`: SUCCESS.
  Die vorhandenen FastLED/Core-Hinweise auf veraltete Treiber bleiben Bibliothekswarnungen.

## Ressourcen

| Wert | Beta.1 | Beta.2 |
| --- | ---: | ---: |
| Tatsächliche OTA-Datei | 1941600 B | 1945184 B |
| Linker-Flash | 1878371 B | 1881943 B |
| Statisches RAM | 68204 B | 68332 B |
| OTA-Dateireserve | 24480 B | 20896 B |
| Sektorgenaue OTA-Reserve | 20480 B | 20480 B |

OTA-Slot weiterhin 1966080 Byte, RAM-Limit 327680 Byte. Reserve bleibt knapp;
kein Nachweis über realen Laufzeitheap oder Versorgung unter 512 LEDs.
OTA-SHA256: `88413cdf99896d9ff1d2113c0b35cf2a9cca43bdf8bfe38bb18d7dcd318a7126`.
Factory ausschließlich zur destruktiven USB-Neuinstallation ab 0x0, niemals OTA.
Tatsächliche Bootloader-/Partitionen-/boot_app0-/App-Offsets und Factory-Prüfungen
stehen im Build-Info des Pakets. Layout bleibt 4 MiB mit zwei 0x1e0000-OTA-Slots
und 192 KiB LittleFS, ohne automatisches Formatieren.

## Artefakte und offene Hardwaretests

Testpaket: `dist/2.1.0-beta.2/ChaosUhr_2.1.0-beta.2_ESP32_TEST.zip`.
OTA/Factory/Prüfsummen, Anleitung, Release Notes, Screenshots und Quellensnapshot
werden getrennt von bereits verteilten Beta.1-Dateien bereitgestellt.
Aktuelle Validatoren prüfen echte OTA-Bytes einschließlich Mutation/Kürzung,
SHA-Fehler, Gegenplattform und Factory-Verwechslung; Paketprüfung dokumentiert
Ergebnis und Offsets in `BUILD_INFO_2.1.0-beta.2.json`.

Offen: tatsächliche zwei 16×16-Module mit verschiedenen Winkeln und korrekter
Verdrahtung, Persistenz nach Stromtrennung, beide OTA-Slots, Anzeige-/Animations-/
Wetter-/Nacht-/MQTT-Helligkeitsregression und längerer Lauf unter Last.
Nutzermeldung zu Beta.1 (26.12.): LittleFS mounted, WLAN verbunden, keine Fehler,
32×16 mit zwei 16×16 aktiv. Dies bestätigt nicht die neuen Beta.2-Drehungen.

# Veröffentlichung ChaosUhr 2.1.0-beta.1 – ESP32-Matrix

Nach ausdrücklicher Nutzerfreigabe am 2026-12-25 als Pre-Release veröffentlicht.
Nur klassischer ESP32-WROOM-32/4 MiB; kein Wemos-Firmwarebuild oder Gerätezugriff.
ESP32-Preview ausdrücklich freigegeben, Wemos-Preview und Stable unverändert.

## Release und Quellstand

- [GitHub Pre-Release](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.1.0-beta.1):
  `prerelease:true`, `draft:false`, nicht Latest/Stable.
- Tag `v2.1.0-beta.1` auf `7158955ae1c7f58966c5890be0b908077d28ea91`.
- Gemeinsamer Branch `chaosuhr-2.0`; anschließender reiner Dokumentationscommit
  ändert weder Tag noch geprüfte Firmware/Assets/Testpaket.
- Firmwarequellen `428ae5b`, ursprünglicher geprüfter Paketcommit `7abd9cb`.
  Zwischenzeitliche öffentliche README-/Anleitungen-Änderungen aus `906390d`
  wurden erhalten und per Merge aufgenommen. Geprüfte Firmware/BINs bytegleich.
  Der atomare erste Push wurde zuvor ohne Teilveröffentlichung abgewiesen;
  kein Force-Push, kein ersetzter öffentlicher Tag und keine verlorenen Nutzerdaten.
- [Funktionen/Installation/Grenzen](MATRIX_2_1_0_BETA_1.md) und
  [Release Notes](RELEASE_v2.1.0-beta.1.md).

Physische Matrixgröße und Modulanordnung bis 512 WS2812B/GRB-LEDs einstellbar.
32×16/16×32 und zwei 16×16-/32×8-Module werden angeboten. Die **logische
Zeichenfläche bleibt 20×15**: vorhandene Bilder und Texte werden flächenfüllend
oder proportional projiziert, nicht mit mehr nativen Details neu gezeichnet.
Vorhandene `.chaos`-Dateien bleiben erhalten. Matrixhardware ist separat zu
notieren und nicht Teil des bisherigen Einstellungsexports.

## Drei öffentliche Assets

Tatsächliche Asset-URLs aus GitHub-API anonym geladen: HTTP200/HTTPS,
Dateigröße, SHA-256, API-Digest und Bytegleichheit mit den geprüften Dateien.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| [chaosuhr-2.1.0-beta.1-esp32-factory.bin](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.1.0-beta.1/chaosuhr-2.1.0-beta.1-esp32-factory.bin) | 4194304 | `0be3e3c7c7339c24bfb49a041fd3e5fa7d246a0f3001c3d6f5e85c295238987e` |
| [chaosuhr-2.1.0-beta.1-esp32-ota.bin](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.1.0-beta.1/chaosuhr-2.1.0-beta.1-esp32-ota.bin) | 1941600 | `eaa83efbfce1532f7bd23aed0830f10f18250c918ce9fda645390b85e4e4850b` |
| [SHA256SUMS.txt](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.1.0-beta.1/SHA256SUMS.txt) | 208 | `a66ad3c9a9097c1cca4a921d0e082a1c244ef865f4cecc4f851486f9f2b0e962` |

**Factory:** nur destruktive vollständige USB-Neuinstallation ab **0x0**,
überschreibt sämtliche vier MiB einschließlich gespeicherter persönlicher Daten.
Niemals Factory als OTA installieren. Bootloader 0x1000, Partitionen 0x8000,
boot_app0 0xe000, Anwendung 0x10000 aus tatsächlichen PlatformIO-Metadaten;
CSV/bin/MD5, Slots, alle Komponenten und FF-Bereiche geprüft. Partitionen unverändert.

## Ausschließlich ESP32-Preview aktiviert

1. Erst drei Release-Assets öffentlich verifiziert.
2. Anschließend ausschließlich ESP32-OTA als BIN-Commit
   `da724d29011eaa96984a5849e48d9a3a1db925d1` auf `firmware-updates` veröffentlicht.
   Alle vier Manifeste in dieser Phase bytegleich erhalten.
3. Kanonische OTA-URL öffentlich mit HTTP200/CORS `*`, Größe/SHA und den
   tatsächlichen Imagevalidatoren geprüft.
4. Erst danach ausschließlich `preview-esp32.json` mit Commit
   `42ef46b93545231446be3397c1a22d7bea3e7dd4` aktiviert.
5. Vorübergehend alte Raw-Cacheantworten wurden nicht als Erfolg gewertet.
   Kanonische öffentliche Dateien danach bytegleich mit den vorgesehenen
   Daten bestätigt, nicht nur Commit-URL oder Cache-Buster.

- [ESP32-Preview-Manifest](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/preview-esp32.json):
  `2.1.0-beta.1`, `prerelease:true`, `esp32dev/esp32`, Flash4194304,
  Standard-GPIO32 und unveränderte konfigurierbare Pinliste.
- [ESP32-OTA-BIN](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/chaosuhr-2.1.0-beta.1-esp32-ota.bin):
  1941600 Byte, SHA entsprechend obiger Tabelle.
- [Wemos-Preview](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/preview.json) unverändert **2.0.12-beta.3**.
- [Stable Wemos](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/stable.json) und
  [Stable ESP32](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/stable-esp32.json) unverändert **2.0.11**.
- [Latest/Stable-Release 2.0.11](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.0.11)
  einschließlich ID/Beschreibung/Asset-IDs/Größen/Digests und bestehendem Tag unverändert.

Keine alte versionierte Datei ersetzt und keine Factory-Datei im Kanal ergänzt.
Für ESP32 im Updater „Vorabversionen berücksichtigen“ aktivieren. Keine
unbeaufsichtigte Installation. Die erste Installation nutzt die alte GUI.

## Prüfergebnisse und Ressourcen

- **88 Host-PASS-Gruppen**, nochmals 88 aus dem tatsächlich entpackten
  Quellenpaket. Keine Wemos-Firmware gebaut; Tests der gemeinsamen Hostadapter
  sind keine Geräteprüfung.
- **5120 native Geometrie-/Projektionskombinationen**, alle Verdrahtungen,
  Modulreihenfolgen, Hoch-/Querformat, Drehung und Skalierung; vollständige
  eindeutige Indizes und keine Pufferüberschreitung. Default20×15 bytegleich.
- Matrixspeicher-/API-Fehler, atomare Speicherung, Anmeldung/CSRF, Duplikat/NUL,
  aktive Zustände gegenüber Entwürfen und Erhalt aller übrigen Daten geprüft.
- Drei echte Firefox-Szenarien auf Loopback: Desktop/Mobil und
  Speichern/Neustart/Seitenneuladung/Login/wiederhergestellte Maße.
- **128 tatsächliche Updater-Versionsfälle** mit öffentlich geladenen Manifesten,
  vier GUI-Quellständen (2.0.10/2.0.11/2.0.12-beta.3/2.1.0-beta.1),
  beiden Boards, acht installierten Versionen und Preview an/aus. ESP32 bekommt
  Beta.1, Wemos weiterhin Beta.3; gleichwertige/neue Versionen kein Downgrade.
- **28 vollständige Download-/OTA-POST-Simulationen** mit öffentlichen Byteinhalten,
  Zustimmung, Dateiname/Plattform/Größe/SHA/CSRF und ohne Zugangsdaten an GitHub.
  Sämtliche Geräteanfragen nur nachgebildet; keine physische Installation.
- Aktueller sowie originale 2.0.10-/2.0.11-ESP32-Validatoren akzeptieren passende
  öffentliche Firmware und verwerfen Mutation, Kürzung, falsche SHA, Gegenchip
  und Factory. Source-/BIN-/ZIP-/neue Git-Commit-Prüfung auf bekannte lokale
  Geheimnisse und Tokenmuster bestanden; keine privaten Konfigurationen veröffentlicht.
- OTA-BIN **1941600 B**, Slot1966080 B, Dateireserve **24480 B**, sektorgenau
  **20480 B**. Linker-Flash1878371 B. Statisches RAM **68204/327680 B**.
  Gegenüber Beta.3 wächst die BIN um14880 B und das statische RAM um1544 B.
  Die OTA-Reserve bleibt knapp; keine größere Partition oder automatische Löschung.
- Factory4194304 B. Lokales Paket
  `dist/2.1.0-beta.1/ChaosUhr_2.1.0-beta.1_ESP32_TEST.zip`,
  SHA `68ce6298f58f6a54c4490fa7151e5f91579db2452dc82c184596a668fc38e835`.
  Originalpaket und historische Distributionen unverändert.

**Hardwaretest steht aus:** echte512LED-/Modulverdrahtung, Versorgung, gespeicherte
Matrix-/WLAN-/MQTT-Werte nach Stromtrennung, sämtliche Anzeigen/Nacht-AUS/
MQTT-Helligkeit, erneute Anmeldung, beide realen OTA-Slots, USB-Setup ohne Matrix
sowie Stack/Heap/Temperatur/Langzeitverhalten. Keine Unterstützung anderer
ESP32-Familien, HUB75 oder RGBW aus den Tests ableiten. Keine weiteren Funktionen
oder Beta.2 begonnen.

Private Nachweise: `.pio/dev-2.1.0/.pio/publish-matrix/`, insbesondere
`release-assets-public.json`, `phase1-public.json`, `phase2-public.json`,
`public-channel-tests.log`, `public-native-tests.log` und `final-verification.json`.

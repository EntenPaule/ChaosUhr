# Veröffentlichung ChaosUhr 2.0.12-beta.3

Nach ausdrücklicher Nutzerfreigabe am 2026-12-05 veröffentlicht und öffentlich
geprüft. Keine weiteren Firmwareänderungen oder Builds, keine automatische
Installation, keine Gerätezugriffe und keine weitere Beta begonnen.

## Release und unveränderter Quellstand

- [Gemeinsames Pre-Release](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.0.12-beta.3):
  `prerelease=true`, `draft=false`, nicht Latest/Stable.
- Tag `v2.0.12-beta.3` exakt auf freigegebenem Commit
  `46613e9c2fad2a8f7c4932f2ef28ec047dbbfe15`.
- Öffentlicher Hauptbranch `chaosuhr-2.0`; anschließende reine
  Veröffentlichungsdokumentation ändert weder Tag noch Firmware/Assets/Testpaket.
- [Deutsches Changelog](RELEASE_v2.0.12-beta.3.md),
  [Entwicklungsbericht, Screenshots und Hardwaretestplan](ENTWICKLUNG_2_0_12_BETA_3.md).
- Keine Versionsliste, keine automatischen Downgrades, keine neuen Manifeste:
  nur bestehende Stable-/Preview-Kanäle und manuelle BIN-Installation.

## Vier öffentliche Release-Assets

Tatsächliche Asset-URLs aus GitHub-API, anonym heruntergeladen und auf HTTP200,
HTTPS, Bytezahl, SHA-256, GitHub-Digest und Bytegleichheit mit den freigegebenen
Dateien geprüft.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| [chaosuhr-2.0.12-beta.3-esp32-factory.bin](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.0.12-beta.3/chaosuhr-2.0.12-beta.3-esp32-factory.bin) | 4194304 | `974e2a936422d31438782efe1ce1711edc89fd41671b7ec8936cfce8eb4ba502` |
| [chaosuhr-2.0.12-beta.3-esp32-ota.bin](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.0.12-beta.3/chaosuhr-2.0.12-beta.3-esp32-ota.bin) | 1926720 | `0a77e8c87b6bb530c7dc27d5cceafeec2c42e7032e6809a3ee3a170ae5c86566` |
| [chaosuhr-2.0.12-beta.3-esp8266.bin](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.0.12-beta.3/chaosuhr-2.0.12-beta.3-esp8266.bin) | 672880 | `bd0060229bf403334c06153f5bb464a6600ad890aed78317fb4d42250678b4b6` |
| [SHA256SUMS.txt](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.0.12-beta.3/SHA256SUMS.txt) | 311 | `e5f429b444ace54acd74c925f974b4863177808222113d4b209cc30ced77d6f6` |

**ESP32 Factory:** ausschließlich destruktive USB-Neuinstallation ab **0x0**;
überschreibt die gesamten 4 MiB einschließlich gespeicherter Daten, niemals OTA.
Kein Factory-Image im OTA-Kanal. Vier notwendige Bestandteile/Offsets und
FF-Bereiche anhand der bestehenden Build-Metadaten erneut bestätigt.

## Preview und unverändertes Stable

1. Zuerst öffentlich geprüfte Release-OTAs unverändert als BIN-only-Commit
   `d0b8c982cb91119db97697db4f99dc1a20451569` auf `firmware-updates` veröffentlicht.
2. Anschließend beide kanonischen BIN-URLs mit HTTP200, CORS `*`, tatsächlicher
   Größe und SHA geprüft; alle vier Manifeste blieben in dieser Phase unverändert.
3. Erst danach ausschließlich `preview.json`/`preview-esp32.json` mit Commit
   `0cb5ba561ae41f31c7368d5bd52987f2de2bab03` aktiviert.
4. Zunächst beobachtete alte GitHub-Raw-Cacheantworten wurden nicht als Erfolg
   gewertet. Beide kanonischen öffentlichen Manifeste danach erneut abgerufen
   und bytegleich mit den freigegebenen Beta.3-Daten bestätigt.

| Plattform | Preview-Manifest | Öffentliche OTA-BIN | Bytes | Standard-GPIO |
| --- | --- | --- | ---: | ---: |
| d1_mini / esp8266 | [preview.json](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/preview.json) | [OTA-BIN](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/chaosuhr-2.0.12-beta.3-esp8266.bin) | 672880 | 12 |
| esp32dev / esp32 | [preview-esp32.json](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/preview-esp32.json) | [OTA-BIN](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/chaosuhr-2.0.12-beta.3-esp32-ota.bin) | 1926720 | 32 |

Beide Preview-Manifeste: Version `2.0.12-beta.3`, `prerelease:true`, 4194304 B
Flash, korrekte Dateinamen/Größen/SHA und konfigurierbare Pinlisten aus den
freigegebenen Quellen. Alle zuvor vorhandenen Kanaldateien außer den beiden
Preview-JSONs bytegleich. Keine existierende versionierte BIN ersetzt.

Unverändert öffentlich:

- [Stable Wemos 2.0.11](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/stable.json)
- [Stable ESP32 2.0.11](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/stable-esp32.json)
- [Latest/Stable-Release 2.0.11](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.0.11)

Stable-Release-ID/Beschreibung/Asset-IDs/Größen/Digests und bestehende Tags
unverändert. Kein Force-Push, Stable-Freigabemarker oder Stable-Publisher.
Die Vorabversionssuche in der Weboberfläche muss aktiviert sein.

## Abschlussprüfungen und Grenzen

- 128 Fälle mit tatsächlich von den kanonischen öffentlichen URLs bezogenen
  Manifesten und originalem Updater-JavaScript aus 2.0.10, 2.0.11, Beta.2 und
  Beta.3. Beide Boards, acht installierte Versionen, Preview an/aus, unterstützte
  Pins, gleiche/neue Versionen, kein automatisches Downgrade. Gegenchip/Board,
  Factory, ungültige Größe und SHA-Metadaten abgewiesen.
- 32 vollständige Finden→Download→OTA-POST-Simulationen mit tatsächlich öffentlich
  geladenen Firmwarebytes, vier GUI-Quellständen, beiden Boards und vier älteren
  installierten Versionen. Zustimmung, Dateiname/Blobgröße/SHA, CSRF und keine
  Weitergabe von Zugangsdaten an GitHub geprüft. Alle Geräteanfragen simuliert.
- Aktuelle sowie originale 2.0.10-/2.0.11-Validatoren akzeptieren passende
  öffentlich geladene Beta.3-OTAs und verwerfen Gegenchip, Factory, Mutation,
  Kürzung und falsche SHA. Keine neue Firmware kompiliert oder verändert.
- Grundlage: 84 bestandene Hostprüfgruppen, nochmals 84 aus den Paketquellen,
  beide erfolgreichen Builds und sechs echte Firefox-Szenarien mit Loopback-Mocks.
- Wemos OTA 672880 B, Reserve 371584 B, statisches RAM 52308/81920 B.
- ESP32 OTA 1926720 B, Reserve 39360 B beziehungsweise 36864 B sektorgenau,
  statisches RAM 66660/327680 B. Partitionen unverändert; Reserve bleibt knapp.
- Geprüfter Quellstand und Artefakte auf bekannte lokale Geheimnisse sowie
  Tokenmuster gescannt, keine privaten Konfigurationen veröffentlicht.
- **Praktische Hardwaretests der Beta.3 stehen aus:** neue GUI/alle Speicherboxen,
  Format-4-/Altbackup und Farben nach Stromtrennung, unveränderte Nacht-/MQTT-/
  Wetter-/Sensor-/Animationsfunktionen, echter OTA-Neustart/Relogin, beide
  ESP32-Slots, USB-Setup ohne Matrix, WLAN-Persistenz und Langzeitbetrieb.
  Dies ist auch in den öffentlichen Release Notes ausdrücklich gekennzeichnet.
- Die erste Installation aus älterer Firmware nutzt deren bisherigen Updater;
  der neue GUI-Ablauf wird erst nach Installation von Beta.3 verfügbar.

Zunächst praktische Erprobung; keine weitere Beta begonnen.
Private Belege im Entwicklungscheckout unter `.pio/publish-beta3/`, insbesondere
`release-assets-public.json`, `phase1-public.json`, `phase2-public.json`,
`public-version-tests.log`, `public-install-tests.log`, `old-native-tests.log`
und `final-verification.json`. Historische Vorbereitungsdateien im unveränderten
Testpaket bleiben als damaliger Stand archiviert.

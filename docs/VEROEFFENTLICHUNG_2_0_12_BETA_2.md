# Veröffentlichung ChaosUhr 2.0.12-beta.2

Nach ausdrücklicher Nutzerfreigabe am 2026-12-05 öffentlich abgeschlossen.
Keine weiteren Firmwareänderungen oder Builds, kein Gerätezugriff, kein Flashen,
keine automatische Installation und keine Beta.3-Implementierung.

## Release und Quellstand

- Repository: EntenPaule/ChaosUhr, Hauptbranch `chaosuhr-2.0`.
- [Gemeinsames Pre-Release](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.0.12-beta.2),
  `prerelease=true`, `draft=false`, ausdrücklich nicht Latest/Stable.
- Unveränderlicher Tag `v2.0.12-beta.2` auf
  `75245c303171254b834721ed24cce0264e285522`.
- [Deutsches Changelog und Hardwaregrenzen](RELEASE_v2.0.12-beta.2.md).
- [Hardwaretestplan](ENTWICKLUNG_2_0_12_BETA_2.md),
  [Datumsvorschau](previews/2.0.12-beta.2/date.png),
  [Desktop-GUI](previews/2.0.12-beta.2/gui-desktop.png),
  [Smartphone-GUI](previews/2.0.12-beta.2/gui-mobile.png).
- Der nachfolgende reine Dokumentationscommit ändert nur den Veröffentlichungsstatus
  und das ausdrücklich gewünschte Beta.3-Memo. Tag, Firmwarequellen, BINs und
  bereits verteilbare Testpakete bleiben unverändert.

## Vier öffentliche Release-Assets

Alle Downloads über die tatsächlichen GitHub-Assetmetadaten bezogen und ohne
Anmeldung öffentlich heruntergeladen: HTTPS/HTTP200, Bytezahl, SHA-256,
GitHub-Digest und Bytegleichheit mit den freigegebenen Dateien bestätigt.

| Asset / tatsächliche Download-URL | Bytes | SHA-256 |
| --- | ---: | --- |
| [chaosuhr-2.0.12-beta.2-esp32-factory.bin](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.0.12-beta.2/chaosuhr-2.0.12-beta.2-esp32-factory.bin) | 4194304 | `0a6efdc0f39f9e2dfb98194c2898b900668cab5cd4537a8aa0e9a55d4d688ed3` |
| [chaosuhr-2.0.12-beta.2-esp32-ota.bin](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.0.12-beta.2/chaosuhr-2.0.12-beta.2-esp32-ota.bin) | 1920288 | `9041498fa25ec39ed4b56a01e8647e795b9e3fa80f14a845839b2d4f39db42b7` |
| [chaosuhr-2.0.12-beta.2-esp8266.bin](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.0.12-beta.2/chaosuhr-2.0.12-beta.2-esp8266.bin) | 746656 | `6811e95dc61bfd3f90ec367a090d2936c5c98792bc0f1598415cc3a8aa9036ac` |
| [SHA256SUMS.txt](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.0.12-beta.2/SHA256SUMS.txt) | 311 | `cf2db74d2f1a94f0ed4a0f1c85c96fbc31e27d348d3f392f2838ced10a8bdef0` |

**Factory:** destruktive USB-Neuinstallation ab 0x0, überschreibt sämtliche
vier MiB einschließlich gespeicherter Daten; niemals OTA. Kein neues Factory-
Image im Kanal. Nur die beiden Anwendungs-OTAs werden dort angeboten.

## Preview-Updatekanal und Reihenfolge

Erster Kanalcommit **`d25ae6c88dfabeef18ddbb72c86d5d4491583b30`**
enthält ausschließlich die beiden bytegleichen OTA-BINs aus den zuvor öffentlich
geprüften Release-Downloads. Alle vier Manifeste blieben dabei unverändert.
Beide kanonischen Raw-BINs anschließend öffentlich mit HTTP200, CORS `*`,
Bytes/SHA und nativen Firmwarevalidatoren geprüft.

Erst danach wurden mit zweitem Kanalcommit
**`2ff8aa23fe23afb1ae215b39f8370d66663de162`**
ausschließlich `preview.json` und `preview-esp32.json` aktiviert. Danach alle
kanonischen URLs erneut geprüft, erst nach Abklingen zwischenzeitlich alter
GitHub-Raw-Cacheantworten Erfolg bestätigt.

| Plattform | Öffentliches Manifest | Öffentliche OTA-BIN | Bytes |
| --- | --- | --- | ---: |
| Wemos d1_mini / esp8266 | [preview.json](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/preview.json) | [OTA-BIN](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/chaosuhr-2.0.12-beta.2-esp8266.bin) | 746656 |
| ESP32 esp32dev / esp32 | [preview-esp32.json](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/preview-esp32.json) | [OTA-BIN](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/chaosuhr-2.0.12-beta.2-esp32-ota.bin) | 1920288 |

Beide Manifeste `version=2.0.12-beta.2`, `prerelease=true`, Flash 4194304 B,
Dateigröße/SHA passend, Standard-GPIO12 bzw. 32. Konfigurierbare unterstützte
Pinlisten gegen tatsächliche Quellen und Original-Updater geprüft.

Unverändert öffentlich:

- [Stable Wemos 2.0.11](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/stable.json)
- [Stable ESP32 2.0.11](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/stable-esp32.json)
- [Latest/Stable-Release 2.0.11](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.0.11)

Stable-Release-ID, Body, Asset-IDs/Größen/Digests und Tag sowie Beta.1-Tag
unverändert. Beide Stable-Manifeste und sämtliche anderen vorher vorhandenen
Kanaldateien bytegleich bestätigt. Kein Force-Push, Stable-Marker oder manueller
Stable-Workflow. Aktuelle Vorabversion nur bei aktivierter Preview-Suche.

## Prüfergebnisse und Grenzen

- 128 Fälle mit tatsächlichem Updater-JavaScript aus 2.0.10, 2.0.11, Beta.1
  und Beta.2, jeweils beide Chips, acht installierte Versionen, Preview an/aus.
  Beta.1/ältere Stable finden Beta.2 mit Preview; ohne Preview nur Stable;
  gleiche oder neuere Firmware erhält kein automatisches Downgrade. Alle
  unterstützten Pins geprüft, Gegenchip/Board/Factory/Größe/Hash abgewiesen.
- 24 vollständige simulierte Finden→Download→OTA-POST-Abläufe mit tatsächlich
  kanonisch heruntergeladenen BIN-Bytes, vier GUI-Quellständen, beiden Chips und
  installierten Versionen 2.0.10/2.0.11/Beta.1. Zustimmung vor Download,
  Dateiname/Blobgröße/SHA, CSRF, erwartete Firmware-SHA und keine
  Zugangsdatenweitergabe an GitHub geprüft. **Alle Geräteanfragen simuliert.**
- Native aktuelle sowie originale 2.0.10-/2.0.11-Validatoren akzeptieren passende
  öffentlich geladene Beta.2-OTAs und verwerfen Gegenchip, Factory, Mutation,
  Kürzung und falsche SHA. Factory-Komponenten/Offsets/FF-Bereiche erneut geprüft.
- Grundlage weiterhin 82 bestandene Host-Testgruppen, nochmals 82 aus entpacktem
  Quellpaket und beide erfolgreichen Builds. Keine Firmware neu gebaut oder geändert.
- OTA-Dateireserve Wemos 297808 B, ESP32 45792 B, sektorgenau ESP32 45056 B.
- Physische Upgrade-, Persistenz-, RGB-/Datums-, Nacht-/MQTT-, Gesten-, WLAN-,
  OTA- und Langzeittests bleiben auf beiden Boards offen. In Release Notes
  ausdrücklich gekennzeichnet, keine Hardwarefreigabe aus Simulation abgeleitet.

## Beta.3-Memo, keine Umsetzung

[Roadmap](ROADMAP_2_0_12.md): Individuelle RGB-Farben künftig in Backup/Restore
aufnehmen, bestehende Backups weiterhin kompatibel importieren. Dies ist nur
vorgemerkt; keine Schema-, Firmware- oder Backupänderung in diesem Auftrag.
Beta.2 bleibt bei Format 3 ohne neue Farben im Backup.

Private Nachweise im Entwicklungscheckout: `.pio/publish-beta2/`, insbesondere
`release-assets-public.json`, `phase1-public.json`, `phase2-public.json`,
`public-version-tests.log`, `public-install-tests.log`, `old-native-tests.log`
und `final-verification.json`.

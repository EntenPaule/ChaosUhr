# Veröffentlichung 2.0.12-beta.1 abgeschlossen

Nach ausdrücklicher Nutzerfreigabe als gemeinsames GitHub-Pre-Release veröffentlicht.
Kein Latest/Stable-Wechsel, keine zusätzlichen Firmwareänderungen oder Builds,
kein Gerätezugriff, kein Flashen und kein Beginn von Beta 2.

## Quellstand und Veröffentlichung

- Repository: EntenPaule/ChaosUhr, Hauptbranch `chaosuhr-2.0`.
- Unveränderlicher Tag `v2.0.12-beta.1` auf
  `6d2b2e61264504ab2ef55dc8c5834b45945f0ef3`.
- [Pre-Release](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.0.12-beta.1),
  `prerelease=true`, `draft=false`, nicht Latest. Genau vier Assets.
- [Deutsches Changelog, Setup-Gesten und Hardwaregrenzen](RELEASE_v2.0.12-beta.1.md).
- Der nachfolgende Dokumentationscommit ändert nur den Veröffentlichungsstatus;
  Tag, Firmwarequellen, BINs und bestehende Testpakete bleiben unverändert.

## Öffentlich geprüfte Release-Downloads

Alle vier Dateien ohne Anmeldung über die tatsächlichen `browser_download_url`
Metadaten heruntergeladen: HTTP 200, HTTPS, Bytegleichheit, Größe, SHA-256 und
GitHub-Asset-Digest geprüft.

| Asset | Bytes | SHA-256 |
| --- | ---: | --- |
| [chaosuhr-2.0.12-beta.1-esp32-factory.bin](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.0.12-beta.1/chaosuhr-2.0.12-beta.1-esp32-factory.bin) | 4194304 | `469aec988484c0743766aa4eecc6f7b32c8125c046684144da357397f5ef42cf` |
| [chaosuhr-2.0.12-beta.1-esp32-ota.bin](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.0.12-beta.1/chaosuhr-2.0.12-beta.1-esp32-ota.bin) | 1910016 | `938362c776c02f52cc9a5a3f93bd9bb09189babcd56b6c500e477731dda13e4c` |
| [chaosuhr-2.0.12-beta.1-esp8266.bin](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.0.12-beta.1/chaosuhr-2.0.12-beta.1-esp8266.bin) | 735248 | `a1a9a5e395c977bb7c44b561ae6f980d969176d90cdd1f987d5ad17fca5c5743` |
| [SHA256SUMS.txt](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.0.12-beta.1/SHA256SUMS.txt) | 311 | `7d5f1341dad735e1051ac7c48e32ed68b52cff690aa14f97ff288c8ce3238bee` |

**Factory:** destruktive USB-Neuinstallation ab 0x0; überschreibt sämtliche
4 MiB einschließlich gespeicherter Daten. Niemals OTA; kein Factory-Image im
neuen Kanalinhalt. Nur beide Anwendungs-OTAs werden angeboten.

## Preview-OTA-Kanal

Zuerst ausschließlich die beiden OTA-BINs als Kanalcommit `a95228994d41cb5d37cfbc1e838ca4ec28e1e8cd`
veröffentlicht. Anschließend beide kanonischen BIN-URLs mit HTTP 200, CORS `*`,
Bytes/SHA und echten Plattformvalidatoren geprüft, während alle vier Manifeste
noch unverändert waren. Erst dann beide Preview-Manifeste als Commit
`b58a0e4ef8414a401e892289932ee93032e9d4ec` aktiviert.

Kanonische URLs danach erneut geprüft, ausdrücklich nach Abklingen zunächst
beobachteter GitHub-Raw-Cacheantworten mit Beta.3:

- [Wemos Preview](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/preview.json)
- [ESP32 Preview](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/preview-esp32.json)
- [Wemos OTA](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/chaosuhr-2.0.12-beta.1-esp8266.bin)
- [ESP32 OTA](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/chaosuhr-2.0.12-beta.1-esp32-ota.bin)

Beide Preview-Manifeste: `version=2.0.12-beta.1`, `prerelease=true`, 4 MiB Flash,
SHA und Bytezahl passend. Wemos `d1_mini/esp8266`, Standard-GPIO12; ESP32
`esp32dev/esp32`, Standard-GPIO32. Konfigurierbare unterstützte Pinlisten gegen
Firmwarequellen geprüft. Keine Factory-Verweise.

## Verifikation und verbleibende Grenzen

- Originale Updater-JavaScripts aus 2.0.10, 2.0.11 und der Beta mit genau den
  kanonisch heruntergeladenen Manifesten geprüft: 96 Fälle, beide Boards,
  acht installierte Versionen, Preview an/aus, alle unterstützten Pins,
  falscher Chip/Board/Factory/Größe/Hash abgewiesen. Keine Downgrades.
- Zusätzlich zwölf vollständige Finden→Download→OTA-POST-Abläufe mit tatsächlich
  öffentlich geladenen BIN-Bytes für beide Chips, drei GUI-Quellstände und
  installierte Versionen 2.0.10/2.0.11. Explizite Zustimmung, Blobgröße/SHA,
  Dateiname, CSRF, Übergabe der erwarteten SHA und keine Zugangsdatenweitergabe
  an GitHub geprüft. **Alle Geräteanfragen vollständig simuliert.**
- Echte native Firmwarevalidatoren auf den öffentlichen BINs: passende Plattform
  akzeptiert, Gegenplattform/Factory/Mutation/Kürzung/falsche SHA verworfen.
- Bereits bestandene 75 Host-Testgruppen und erfolgreiche Builds bleiben
  Grundlage; keine Firmware für die Veröffentlichung verändert oder neu gebaut.
- GitHub Latest/Stable bleibt `v2.0.11`. Release-ID, Body, Asset-IDs/Größen/Digests
  und Stable-Tag unverändert; beide öffentlichen Stable-Manifeste und sämtliche
  übrigen zuvor vorhandenen Kanaldateien bytegleich bestätigt.
- Physische Installation, reale Tastengesten, WLAN-/MQTT-Reconnect, Matrix,
  Persistenz und Langzeit-/OTA-Hardwaretests der Beta bleiben offen.
  [Manueller Testplan](ENTWICKLUNG_2_0_12_BETA_1.md).

Private Prüfbelege im Entwicklungscheckout: `.pio/publish-beta12/`, insbesondere
`phase1-public.json`, `phase2-public.json`, `release-assets-public.json`,
`public-version-tests.log`, `public-install-tests.log` und `final-verification.json`.

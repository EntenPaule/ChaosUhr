# ChaosUhr 2.1.0 · Veröffentlichungsprüfung

Abgeschlossen am 31.12.2026. Die finale Firmware wurde am 30.12.2026 erstellt.
Nach einer Unterbrechung durch das Nutzungslimit wurden die öffentlichen Dateien
und Kanäle erneut geprüft.

- [Stable-Release](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.1.0), als Latest markiert, vier geprüfte Assets.
- Tag `v2.1.0` auf Quellcommit `923eefffef8c63a218f5e3f9ddb54b1e849e4412`.
- Hauptbranch `chaosuhr-2.0`; Firmwarekanal `firmware-updates`.
- [Stable-Workflow](https://github.com/EntenPaule/ChaosUhr/actions/runs/52825495040) erfolgreich.
- BIN-Commit `efdae3ee503a5fa1d3080eebaea74b9f927ff200`.
- Manifestcommit `69e526ab482303b9047aa6b50422c0405fca4a40`.

## Öffentliche Dateien

| Datei | Byte | SHA-256 |
|---|---:|---|
| [chaosuhr-2.1.0-esp32-factory.bin](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.1.0/chaosuhr-2.1.0-esp32-factory.bin) | 4194304 | `0459f672576d527c02648dd4826d4e23fa1d40dfbd2faefeb7c2fbb4f0b28b4b` |
| [chaosuhr-2.1.0-esp32-ota.bin](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.1.0/chaosuhr-2.1.0-esp32-ota.bin) | 1949504 | `ed57ca54c030eeeda2a59357b310a1a00bbc424dc2bc20d3cd4926434f92305e` |
| [chaosuhr-2.1.0-esp8266.bin](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.1.0/chaosuhr-2.1.0-esp8266.bin) | 685968 | `b246cd446485ab379023b26c1fa27535f40a1b84f90228ccea42297ab8979f09` |
| [SHA256SUMS.txt](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.1.0/SHA256SUMS.txt) | 287 | `1c081006c7f2480984242a5ee5fb576ffb0fc2bb0cc454edeab04eaf9da78dbb` |

Das Factory-Abbild ist ausschließlich für eine vollständige USB-Neuinstallation
ab 0x0 vorgesehen und überschreibt die vorhandenen Daten. Die OTA-Manifeste
verweisen auf die Anwendungsfirmware.

## Öffentliche Kanäle

| Manifest | Version |
|---|---|
| [stable.json](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/stable.json) | 2.1.0 |
| [stable-esp32.json](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/stable-esp32.json) | 2.1.0 |
| [preview.json](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/preview.json) | 2.1.0-beta.3 |
| [preview-esp32.json](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/preview-esp32.json) | 2.1.0-beta.4 |

Alle Release-Dateien wurden anonym über ihre tatsächlichen Download-URLs geladen
und bytegenau mit den lokalen geprüften Dateien verglichen. Die kanonischen
Manifest- und OTA-URLs lieferten HTTP 200 und CORS `*`. Größe, SHA-256,
Board, Chip und LED-Pin-Metadaten passten. Beide Preview-Manifeste und die
bestehenden Tags blieben unverändert.

384 Fälle mit dem tatsächlichen Updater-JavaScript aus acht Quellständen
bestanden, einschließlich Preview ein/aus, gleicher Version und neuerer Beta
ohne automatisches Downgrade. 288 Download-/OTA-POST-Simulationen mit den
öffentlichen Bytes bestanden. Zwölf native Validatorläufe aus sechs
Quellständen auf beiden Plattformen akzeptierten die passende OTA-Datei und
verwarfen Gegenplattform, Factory-Datei, Mutation, Kürzung und falsche SHA-256.

## Hardware und Grenzen

Die finale Wemos-BIN wurde nach lokaler Sicherung auf der freigegebenen Uhr
installiert. Die Übertragung dauerte 14,5 Sekunden. Neustart, Versionsprüfung,
Sitzungsfortsetzung, Zeit, WLAN, LittleFS und der Vergleich der Einstellungen
waren erfolgreich. Der Nutzer bestätigte die normale Anzeige.

Nach der Wemos-spezifischen MQTT-Korrektur blieben die zuvor wiederholten
Speicherfehler und Verbindungsabbrüche während 435 Sekunden aus. Beide
Sensorplätze meldeten danach frische Werte. Drei beim Start abgewiesene
Nachrichten mit MQTT-013 bleiben als offene Beobachtung dokumentiert.

92 Host-Testgruppen und acht Firefox-Szenarien auf lokalen Testservern
bestanden. Die finale ESP32-Version hat einen erfolgreichen Build und ein
validiertes Factory-Layout. Ihr Hardwaretest, die Sichtprüfung an gedrehten
Modulen, Persistenz nach Stromtrennung und Langzeittests stehen weiterhin aus.
Bei der Abschlussprüfung wurden keine Geräte angesprochen.

[Installationshinweise und Ressourcenverbrauch](RELEASE_v2.1.0.md)

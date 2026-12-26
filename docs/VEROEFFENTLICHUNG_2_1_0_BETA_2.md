# Veröffentlichung 2.1.0-beta.2 – ESP32-Moduldrehung

Am 26.12.2026 nach ausdrücklicher Nutzerfreigabe als Pre-Release veröffentlicht.
Nur ESP32-WROOM-32/4 MiB; kein Wemos-Build und kein Gerätezugriff.

## Quellstand und Downloads

- [Pre-Release](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.1.0-beta.2),
  prerelease:true, draft:false, nicht Latest/Stable.
- Tag `v2.1.0-beta.2` auf `25a38e38971d1a788df92e0bc589fd8f40fe9d5c`.
- Öffentlicher Branch `chaosuhr-2.0`, Firmwarequellen `76675a2`.
  Nachfolgender Dokumentationsabschluss ändert Firmware und Tag nicht.
- Individuelle Drehung je Modul 0°/90°/180°/270° mit nummerierter Vorschau;
  [Bedienung](MATRIX_2_1_0_BETA_2.md), [Entwicklungsnachweise](ENTWICKLUNG_2_1_0_BETA_2.md),
  [Release Notes](RELEASE_v2.1.0-beta.2.md).

Drei tatsächliche Release-Assets anonym öffentlich heruntergeladen, HTTP200,
HTTPS, Bytegleichheit, Dateigröße, SHA-256 und API-Digest geprüft:

| Datei | Byte | SHA-256 |
| --- | ---: | --- |
| [chaosuhr-2.1.0-beta.2-esp32-factory.bin](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.1.0-beta.2/chaosuhr-2.1.0-beta.2-esp32-factory.bin) | 4194304 | `8eeff1bb57dd2ee140dd7d997e74fcbffe56673bd4929a27a1079a05b02741ea` |
| [chaosuhr-2.1.0-beta.2-esp32-ota.bin](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.1.0-beta.2/chaosuhr-2.1.0-beta.2-esp32-ota.bin) | 1945184 | `88413cdf99896d9ff1d2113c0b35cf2a9cca43bdf8bfe38bb18d7dcd318a7126` |
| [SHA256SUMS.txt](https://github.com/EntenPaule/ChaosUhr/releases/download/v2.1.0-beta.2/SHA256SUMS.txt) | 208 | `c74a617e65cb498132593177adb90552eab2259c5fa9abaa9400ae04bfcbf65b` |

**Factory nur destruktive USB-Neuinstallation ab 0x0, niemals OTA.** Tatsächliche
Offsets 0x1000/0x8000/0xe000/0x10000 aus PlatformIO-Metadaten mit Komponenten,
CSV/bin/MD5, allen FF-Bereichen und 4-MiB-Layout verifiziert. Partitionen unverändert.

## ESP32-Preview

Erst Release-Assets prüfen, dann ausschließlich die ESP32-OTA-Datei veröffentlichen
und an ihrer kanonischen URL HTTP200/CORS `*`, Größe/SHA und Bytes prüfen.
Alle vier Manifeste dabei unverändert. BIN-Commit: `d67f02dc9d4bb77da0dae43267b2b5ee65928449`.
Erst danach `preview-esp32.json` aktivieren: `7e6305f93bb5eb49ac83951a3fd2bdc7369c0f66`.
Die vorübergehende alte CDN-Antwort wurde abgewartet; Abschluss erst nach
korrekter Antwort an der tatsächlichen öffentlichen URL, ohne Cache-Buster.

- [ESP32-Preview](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/preview-esp32.json): 2.1.0-beta.2,
  prerelease:true, esp32dev/esp32, 4 MiB, Standard-GPIO32 und bestehende Pinliste.
- [OTA-Datei](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/chaosuhr-2.1.0-beta.2-esp32-ota.bin):
  1945184 Byte, SHA-256 entsprechend Tabelle.
- [Wemos-Preview](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/preview.json): bytegleich 2.0.12-beta.3.
- [Stable Wemos](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/stable.json) und
  [Stable ESP32](https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/stable-esp32.json): bytegleich 2.0.11.
- Latest/Stable-Release 2.0.11, Beschreibung und Asset-IDs/Größen/Digests unverändert.

Alle anderen Kanaldateien unverändert, keine ältere BIN ersetzt, kein Factory-Image
im Updatekanal und kein Force-Push. Im ESP32-Updater „Vorabversionen berücksichtigen“
aktivieren. Keine automatische Geräteinstallation.

## Testergebnisse und Ressourcen

- Gesamte Hosttestsuite: 88 PASS-Gruppen.
- 5120 bisherige Geometrie-/Projektionsfälle plus 512 neue Rotationskombinationen;
  unabhängige Eckindizes, rechteckige Module, alle Verdrahtungen, 512 Einzelmodule.
- Alte 20×15-Zuordnung bytegleich; Format-1-Import schreibfrei, Format 2 atomar,
  Fehler-/Abbruchtests und API-/Session-/CSRF-Schutz bestanden.
- Drei echte Firefox-Szenarien auf Loopback-Mocks: Desktop/Mobil und
  Speichern/Neustart/Relogin/wiederhergestellter Winkel. Keine Gerätetests.
- ESP32-PlatformIO-Build SUCCESS. OTA-Datei 1945184 Byte, RAM 68332/327680 Byte,
  Dateireserve 20896 Byte, sektorgenaue Reserve 20480 Byte. Reserve bleibt knapp.
- Aktuelle und originale 2.0.10-/2.0.11-ESP32-Validatoren akzeptieren öffentliche
  OTA-Bytes und verwerfen Mutation, Kürzung, falsche SHA, Gegenchip und Factory.
- 128 Fälle mit tatsächlicher Updaterlogik aus 2.0.10/2.0.11/Beta.1/Beta.2,
  beiden Boards, acht Versionen und Preview an/aus. ESP32 bekommt Beta.2;
  Wemos weiterhin Beta.3; gleichwertige/neue Versionen kein automatisches Downgrade.
- 32 vollständige Finden/Download/POST-Simulationen mit öffentlichen Bytes,
  ausdrücklicher Zustimmung und Plattform-/Größen-/SHA-/CSRF-Prüfung.
  Alle Geräteanfragen nur Mocks. Keine Geräteverbindung oder Installation behauptet.
- Öffentliche Quellen, neue Commit-Historie und Artefakte auf bekannte private
  Zugangsdaten, Token- und Schlüsselmerkmale geprüft. Keine privaten Dateien veröffentlicht.
- Testpaket lokal `dist/2.1.0-beta.2/ChaosUhr_2.1.0-beta.2_ESP32_TEST.zip`,
  SHA `8fe4cda772ee7879e040d1c2461a4ed0417e45c91047f6018144262bce80b8e9`.
  Quellenpaket dokumentiert den geprüften Firmwarequellcommit 76675a2;
  nachfolgende reine Veröffentlichungsdokumentation ändert seine Dateien nicht.

## Hardwaregrenzen

Beta.2-Drehungen, reale beiden 16×16-Module, Persistenz nach Stromtrennung,
USB-Ersteinrichtung, beide OTA-Slots und Langzeit-/Versorgungstests offen.
Beta.1-Nutzerrückmeldung bestätigt WLAN, gemounteten Speicher und aktive 32×16;
kein Nachweis für neue Beta.2. Alte Geometriedateien bleiben lesbar. Manuelles
Downgrade auf Beta.1 versteht Format 2 nicht (FS-028/Standardgeometrie).
Geplante achtstellige Einrichtungscodes, Speicherbox auf Übersicht und Webflasher
nicht umgesetzt. Keine weitere Beta begonnen.

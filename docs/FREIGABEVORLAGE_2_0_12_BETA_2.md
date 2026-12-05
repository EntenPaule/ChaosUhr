# Historische Freigabevorlage 2.0.12-beta.2

Historischer Stand vor Nutzerfreigabe; inzwischen ausdrücklich freigegeben und
öffentlich abgeschlossen: [Veröffentlichungsbericht](VEROEFFENTLICHUNG_2_0_12_BETA_2.md).

Die nachfolgende lokale Vorbereitung war keine Veröffentlichungsfreigabe. Kein Push,
kein Tag (auch nicht lokal), kein GitHub-Draft/Release und keine öffentliche
Manifeständerung ohne neue ausdrückliche Nutzerfreigabe.

- Ziel ausschließlich EntenPaule/ChaosUhr, gemeinsamer Quellstand für Wemos/ESP32.
  Arbeitsbranch `dev/2.0.12-beta.2`, Sicherung der Basis vorhanden.
- Tag nach Freigabe `v2.0.12-beta.2` auf dem final geprüften Commit.
  Release „ChaosUhr 2.0.12-beta.2“, Pre-Release, nicht Latest/Stable.
- [Deutsches Changelog](RELEASE_v2.0.12-beta.2.md), vier Assets aus
  `dist/2.0.12-beta.2/release`: drei eindeutig bezeichnete BINs und SHA256SUMS.txt.
  Factory klar als destruktive USB-Neuinstallation ab 0x0/niemals OTA beschriften.
- Nur Preview aktivieren, niemals Stable-Publisher oder Stable-Freigabemarker.
  Lokale Kanaldateien in `dist/2.0.12-beta.2/preview`: ausschließlich beide OTA-
  BINs und die zwei Preview-Manifeste. Keine Factory im Kanal.

## Vorgesehene Zuordnung

| Manifest | Board / Chip | OTA-Datei | Bytes | GPIO-Standard |
| --- | --- | --- | ---: | ---: |
| preview.json | d1_mini / esp8266 | chaosuhr-2.0.12-beta.2-esp8266.bin | 746656 | 12 |
| preview-esp32.json | esp32dev / esp32 | chaosuhr-2.0.12-beta.2-esp32-ota.bin | 1920288 | 32 |

Beide `version=2.0.12-beta.2`, `prerelease=true`, Flash 4194304 B, SHA passend zu
den jeweiligen BINs. Konfigurierbare Pinlisten aus den tatsächlichen Quellen.
Manifestbasis unverändert aus `UPDATE_BASE` in include/ota_ui.h:
`https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/`.
Die geplanten Beta.2-BIN-URLs sind noch nicht veröffentlicht.

## Ablauf nach ausdrücklicher Freigabe

1. Remote-Branchspitzen/Tag-/Release-Abwesenheit neu prüfen und fremde Änderungen
   erhalten. Lokale Dateien/Quellen/SHA gegen geprüften Stand verifizieren.
2. Quellstand ohne Force-Push veröffentlichen, Tag auf genau diesem Commit und
   vollständigen Pre-Release mit vier Assets erstellen; ausdrücklich nicht Latest.
3. Tatsächliche Asset-Download-URLs aus GitHub-Metadaten beziehen, öffentlich
   herunterladen und Bytes/Größe/SHA/API-Digests prüfen.
4. Sauberen aktuellen `firmware-updates`-Checkout und Baseline aller vorhandenen
   Dateien sichern. Erster Kanalcommit/Push nur beide OTA-BINs aus den geprüften
   Release-Downloads, niemals vorhandene versionierte Dateien ersetzen.
5. Kanonische Raw-BIN-URLs HTTP200/HTTPS/CORS/Größe/SHA/Plattform prüfen.
6. Erst danach zweiter Kanalcommit/Push nur preview.json und preview-esp32.json.
7. Alle vier kanonischen Manifeste und neuen OTA-BINs öffentlich erneut prüfen.
   Raw-Cache abwarten; keine reine Cache-Buster- oder Commit-URL-Prüfung genügt.
8. Tatsächliche Updater aus 2.0.10/2.0.11/Beta mit den öffentlichen Inhalten auf
   beiden Boards prüfen: Preview findet Beta.2 aus Beta.1/älterer Stable,
   ohne Preview nur Stable, gleiche/neue Versionen ohne Downgrade. Geräte-HTTP
   ausschließlich simulieren. Native Validatoren zusätzlich auf realen Downloads.
9. Stable 2.0.11, Release/Latest/Tag/Assets, stable.json/stable-esp32.json und alle
   anderen vorherigen Kanaldateien unverändert bestätigen. Erst danach vollständigen
   Abschluss melden. Bei Fehlern ausdrücklich unvollständig, keine Geräteaktion.

Aktueller öffentliche Ausgang laut bestehendem lokalen Abschluss: Hauptbranch
`cf3a08578c567d34cde46d47b91bb782be1affaf`, Kanal
`b58a0e4ef8414a401e892289932ee93032e9d4ec`, Preview Beta.1 und Stable 2.0.11.
Dies ist eine gespeicherte Baseline und keine in diesem Auftrag neu durchgeführte
öffentliche Erreichbarkeitsprüfung. Hardwaretests bleiben offen.

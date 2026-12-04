# Historische Freigabevorlage: ChaosUhr 2.0.12-beta.1

**Historischer Stand vor Nutzerfreigabe: lokal vorbereitet, nicht zur Veröffentlichung freigegeben.** Kein Push,
Tag, GitHub-Release oder öffentlicher Manifestwechsel in diesem Auftrag.
Diese Vorlage und lokale Commits ersetzen keine ausdrückliche Nutzerfreigabe.

Inzwischen ausdrücklich freigegeben und öffentlich abgeschlossen:
[Veröffentlichungsbericht](VEROEFFENTLICHUNG_2_0_12_BETA_1.md). Die nachfolgende
Vorlage bleibt als Nachweis des vorher vorgelegten Umfangs erhalten.

## Konkreter Veröffentlichungsumfang

- Repository ausschließlich `EntenPaule/ChaosUhr`, Quell-Zielbranch `chaosuhr-2.0`.
  Vorbereitung auf `dev/2.0.12-beta.1`. Öffentlicher Hauptbranch bei Prüfung:
  `5b39463c02f6d8cd553ce426bbf4f00d36859fc7`. Dessen neuer MakerWorld-README-Link
  ist ohne Firmwareänderung lokal zusammengeführt. Kein Force-Push.
- Tag **`v2.0.12-beta.1`** erst nach Freigabe auf dem final geprüften gemeinsamen
  Quellstand erstellen. Keinen vorhandenen Tag ersetzen. Release-Titel
  **ChaosUhr 2.0.12-beta.1**, `prerelease=true`, `draft=false`, `make_latest=false`.
  Release Notes aus [RELEASE_v2.0.12-beta.1.md](RELEASE_v2.0.12-beta.1.md).
- Genau vier Assets aus [dist/2.0.12-beta.1/release](../dist/2.0.12-beta.1/release/):
  `chaosuhr-2.0.12-beta.1-esp8266.bin`,
  `chaosuhr-2.0.12-beta.1-esp32-ota.bin`,
  `chaosuhr-2.0.12-beta.1-esp32-factory.bin`, `SHA256SUMS.txt`.
  Factory zusätzlich als destruktive USB-Neuinstallation, niemals OTA, beschriften.
- Kanalbranch ausschließlich `firmware-updates`, Ausgang
  `3f4776ce40acad2341008d960013356655fcb126`.
  [Lokale Kanalvorbereitung](../dist/2.0.12-beta.1/preview/) enthält genau die
  beiden OTA-BINs und `preview.json`/`preview-esp32.json`. Beide Manifeste:
  `version=2.0.12-beta.1`, `prerelease=true`.
- `stable.json`, `stable-esp32.json`, alle vorhandenen Kanaldateien und
  Stable-Release/Latest/Tag `v2.0.11` unverändert erhalten. Den Stable-Publisher
  nicht für diese Beta benutzen; keinen Stable-Freigabemarker setzen und den
  Stable-Workflow nicht manuell aktivieren. Kein CI-Umbau.

## Manifestzuordnung und öffentliche URLs

Basis aus der tatsächlichen Firmwarekonstante `UPDATE_BASE` in `include/ota_ui.h`:
`https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/`.

| Manifest (unter dieser Basis) | Board / Chip | OTA-Datei | Bytes | Standardpin / unterstützte GPIOs |
| --- | --- | --- | ---: | --- |
| `preview.json` | d1_mini / esp8266 | chaosuhr-2.0.12-beta.1-esp8266.bin | 735248 | 12 / 4,5,12,13,14 |
| `preview-esp32.json` | esp32dev / esp32 | chaosuhr-2.0.12-beta.1-esp32-ota.bin | 1910016 | 32 / 13,14,18,19,21,22,23,25,26,27,32,33 |

Flashgröße jeweils 4194304 B, `configurable_led_pin=true`. Pinwerte gegen
`include/display_options.h`, SHA gegen originale unveränderte Test-BINs geprüft.
Neue BIN-URLs sind **geplant, noch nicht öffentlich bereitgestellt**.
Die kanonischen Manifest-URLs existieren bereits, liefern bis zur Freigabe aber
weiterhin Beta.3. Kein öffentlich erfolgreicher Beta.1-OTA-Check wird behauptet.

- https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/preview.json
- https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/preview-esp32.json

## Ausführung ausschließlich nach ausdrücklicher Freigabe

1. Arbeitsstatus, finalen Commit, Tag-/Release-Abwesenheit und aktuelle Remote-
   Branchspitzen erneut prüfen. Fremde Änderungen erhalten. Vorbereitete Assets
   erneut gegen `SHA256SUMS.txt` und ursprüngliche Beta.1-Dateien prüfen.
2. Den freigegebenen Quellstand ohne Force auf `chaosuhr-2.0` pushen. Tag auf
   exakt diesen Commit erstellen/pushen und als Pre-Release veröffentlichen,
   ausdrücklich nicht als Latest. Die vier Assets vollständig hochladen.
3. Release über die GitHub-API erneut lesen: Tag, Commit, `prerelease=true`,
   `draft=false`, vollständige Assets. Download-URLs ausschließlich aus diesen
   tatsächlichen Assetmetadaten verwenden; jede Datei öffentlich herunterladen
   und Bytezahl/SHA/Byteidentität gegen die lokale Vorbereitung prüfen.
4. Sauberen Kanalcheckout vom aktuellen `firmware-updates` erstellen. Alle
   bestehenden Dateiinhalte und Stable-Dateien sichern. Fehlende versionierte
   OTA-BINs aus den geprüften Release-Downloads übernehmen; existierende Dateien
   nur bei exakter Bytegleichheit akzeptieren. **Erster Kanalcommit/Push nur BINs.**
5. Beide kanonischen öffentlichen Raw-BIN-URLs prüfen: HTTP 200, HTTPS, CORS `*`,
   Bytezahl, SHA und Plattform. Bei Fehler keine Manifeste aktivieren.
6. Erst danach beide vorbereiteten Preview-Manifeste einsetzen. **Zweiter
   Kanalcommit/Push ausschließlich preview.json und preview-esp32.json.**
   Keine Factory-Datei in den Kanal aufnehmen; Stable-Dateien bytegleich prüfen.
7. Alle vier kanonischen öffentlichen Manifeste erneut laden, neue Preview-
   BINs erneut herunterladen. Raw-Cache-Verzögerungen abwarten; keine reine
   Cache-Buster- oder Commit-URL-Prüfung als kanonischen Erfolg ausgeben.
8. Echten Updater aus 2.0.10, 2.0.11 und der Beta mit genau den öffentlichen
   Manifestinhalten auf beiden Plattformen testen. Preview an: ältere Stable
   findet Beta.1; Preview aus: nur Stable 2.0.11; gleiche/neue Versionen bekommen
   kein automatisches Downgrade. Kein Geräteupload.
9. GitHub Latest bleibt `v2.0.11`; dessen Release-ID, Asset-IDs/Digests und Tag-
   Commit gegen Ausgangssnapshot prüfen. Stable-Manifeste und übrige Kanaldateien
   unverändert. Erst jetzt öffentliche Veröffentlichung/Preview-Aktivierung
   vollständig abgeschlossen melden. Bei Fehler ausdrücklich unvollständig.

## Lokale Prüfungen und Grenzen

`python3 scripts/prepare_beta12_release.py` bereitet nur offline vor bzw. prüft
bytegleiche vorhandene Dateien; kein Netzwerk, Build, Tag oder Push. Grundlage
ist ein lesend bezogener privater Snapshot der vier öffentlichen Manifeste.
Beide echten OTA-Validatoren und Factory-Komponenten-/FF-Vergleich werden erneut
ausgeführt. Bereits verteilte Testpakete werden nicht überschrieben.

`tests/test_preview_beta12.js` führt die tatsächlichen Updater aus 2.0.10,
2.0.11 und dem aktuellen Stand aus: beide Chips, acht installierte Versionen,
Preview an/aus, alle unterstützten Pins und negative Board-/Chip-/Factory-/
Größen-/Hashfälle. Bestehende SemVer-Sortierung bleibt unverändert: Bei gleicher
Grundversion sortiert `dev` lexikalisch nach `beta`; von `2.0.12-dev.1` wird daher
kein automatisches Update auf diese Beta angeboten. Ausschließlich simulierte HTTP-Antworten, keine Gerätezugriffe.

Die früheren 75 Host-PASS-Gruppen und beide erfolgreichen Firmware-Builds bleiben
gültig, weil keine Firmwarequelle geändert wird. Neue Hardwaretests bleiben
offen; Details und manuelle Abläufe in den Release Notes und im Entwicklungsbericht.
Diese Vorbereitung veröffentlicht auch kein Draft-Release auf GitHub.

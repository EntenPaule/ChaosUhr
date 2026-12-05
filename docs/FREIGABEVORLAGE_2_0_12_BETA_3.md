# Historische Freigabevorlage 2.0.12-beta.3

Nach separater ausdrücklicher Freigabe für Commit `46613e9` inzwischen veröffentlicht.
[Veröffentlichungsbericht](VEROEFFENTLICHUNG_2_0_12_BETA_3.md).
Die nachfolgende Vorlage beschreibt den historischen Vorbereitungsstand.
Die damalige lokale Vorbereitung allein war keine Veröffentlichungsfreigabe.

Nach separater ausdrücklicher Freigabe vorgesehen:

1. Geprüften gemeinsamen Quellstand aus `dev/2.0.12-beta.3` übertragen.
2. Tag `v2.0.12-beta.3` und gemeinsames Pre-Release, niemals Latest/Stable.
3. Vier Assets aus `dist/2.0.12-beta.3/release`: Wemos-OTA, ESP32-OTA,
   ESP32-Factory und `SHA256SUMS.txt`; Factory eindeutig nur destruktiv USB/0x0.
4. Release-Downloads öffentlich auf Größe/SHA prüfen.
5. Erst die zwei versionierten OTA-BINs aus `dist/2.0.12-beta.3/preview`
   im bestehenden Kanalbranch veröffentlichen und öffentlich prüfen.
6. Danach ausschließlich `preview.json` und `preview-esp32.json` aktivieren,
   kanonische öffentliche Downloads, Metadaten und echten Versionsvergleich
   beider Plattformen prüfen. Niemals Factory im OTA-Kanal.
7. Stable 2.0.11, Stable-Manifeste und vorhandene versionierte Dateien unverändert.

Vorgesehene Basis-URL bleibt
https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/ .
Lokale Manifeste enthalten keine neue öffentliche Freigabe und werden derzeit
nicht hochgeladen. [Changelog und Grenzen](RELEASE_v2.0.12-beta.3.md).

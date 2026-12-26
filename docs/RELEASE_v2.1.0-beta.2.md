# ChaosUhr 2.1.0-beta.2 – ESP32-Moduldrehung

Pre-Release ausschließlich für **klassischen ESP32-WROOM-32 mit 4 MiB Flash**.
Die bestehende Wemos-Preview bleibt 2.0.12-beta.3, Stable bleibt 2.0.11.

## Neu

Jedes verkettete Modul kann sein Bild unabhängig um **0°, 90°, 180° oder 270°**
drehen. Damit lassen sich insbesondere zwei gegeneinander gedrehte 16×16-Module
korrigieren. Unter **System → Matrixgröße & Module → Modul in der Datenkette**
auswählen, **Zusätzliche Bilddrehung** setzen, Vorschau prüfen und speichern.
Von vorne gesehen, im Uhrzeigersinn. Modul 1 beginnt an LED 0; die Position folgt
Datenkette und Modulreihenfolge. Für zwei 16×16-Module Gesamtmaß 32×16 oder 16×32 wählen.

Die optionale 180°-Wechseldrehung bleibt erhalten und wird zum individuellen
Winkel addiert. Standardverdrahtung sowie logische 20×15-Uhrbilder/Animationen
bleiben unverändert. Kein HUB75/RGBW, keine nativen 512-Pixel-Animationsdateien.

Alte Geometriedateien werden schreibfrei gelesen. Erst bewusstes Speichern einer
Änderung schreibt Format 2 atomar. **Manuelles Firmware-Downgrade auf Beta.1:**
Diese versteht das neue Format nicht (FS-028, Standardgeometrie 20×15).
EEPROM, WLAN/Admin, MQTT, Backup 4 und Partitionen bleiben unverändert.
Matrixhardware wird weiterhin separat eingestellt und ist nicht im Backup.

## Dateien und Installation

- `chaosuhr-2.1.0-beta.2-esp32-ota.bin`: Update einer vorhandenen ESP32-Uhr.
- `chaosuhr-2.1.0-beta.2-esp32-factory.bin`: **destruktive USB-Neuinstallation ab
  0x0**. Überschreibt gespeicherte Flash-Daten. **Niemals als OTA verwenden.**
- `SHA256SUMS.txt`: SHA-256 für beide Firmwaredateien.

Bei vorhandener Uhr OTA verwenden; Einstellungen und Animationen vorher sichern.
Bei fabrikneuem Speicher bewusst den Datenspeicher einrichten. Kein Autoformatieren.
Bei dunkler oder verzerrter Matrix kann zunächst der vorhandene USB-Setuphelper
helfen; Einrichtungscode weiterhin zwölf Ziffern, nur vor Admin-Einrichtung und
innerhalb der ersten fünf Minuten. Danach WLAN/Admin und tatsächliche Matrix
in der GUI einrichten. Details: [Matrixanleitung](https://github.com/EntenPaule/ChaosUhr/blob/v2.1.0-beta.2/docs/MATRIX_2_1_0_BETA_2.md).

## Prüfungen und Grenzen

88 Host-PASS-Gruppen, drei echte Firefox-Szenarien auf Loopback-Mocks, ESP32-Build,
OTA-Negativtests und tatsächliches Factory-Layout erfolgreich geprüft.
OTA-Datei 1945184 Byte, Dateireserve 20896 Byte, sektorgenaue Reserve 20480 Byte;
statisches RAM 68332/327680 Byte. Speicherreserve bleibt knapp, Partitionen unverändert.

**Neue Beta.2 noch nicht auf echter Hardware geprüft.** Offen sind insbesondere
beide 16×16-Module mit individuellen Winkeln, Persistenz nach Stromtrennung,
beide OTA-Slots, USB-Ersteinrichtung und längerer Lauf unter Last. Bestehende
Beta.1-Nutzerrückmeldung bestätigt WLAN, eingebundenen Datenspeicher und 32×16;
sie ersetzt keinen Hardwaretest der neuen Drehungen. Kein Wemos-Build und keine
automatische Installation auf Geräten.

Die vorgemerkten achtstelligen Einrichtungscodes, Speicherhinweise auf der Übersicht
und ein Webflasher sind nicht Bestandteil dieses Pre-Release.

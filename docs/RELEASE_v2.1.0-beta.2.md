# ChaosUhr 2.1.0-beta.2 – lokale ESP32-Testversion

Individuelle Bilddrehung je verkettetem Modul: 0°, 90°, 180° oder 270°,
mit direkter nummerierter Vorschau. Damit lassen sich insbesondere zwei
gegeneinander gedrehte 16×16-Module unabhängig korrigieren.

Alte Geometriedateien und die bisherige 180°-Wechseldrehung bleiben nutzbar.
Nur nach bewusstem Ändern/Speichern wird das erweiterte Geometrieformat 2
atomar geschrieben. Bei manuellem Firmware-Downgrade auf Beta.1 wird dieses
Format nicht verstanden (FS-028, Standardgeometrie); daher kein stilles Downgrade.

Keine Änderungen an Uhrbildern, Animationen, WLAN/Admin-Einrichtung, MQTT,
Helligkeit, Nachtmodus, EEPROM, Credentials, Backupformat oder Partitionen.
Die 20×15-Inhalte werden weiterhin auf die physische Fläche skaliert.

Nur ESP32-WROOM-32/4 MiB gebaut. Physische Hardwaretests der neuen Drehungen,
Persistenz und beider OTA-Slots stehen aus. Bestehende Beta.1-Artefakte bleiben
unverändert. Kein Push, Tag, Release oder öffentlicher Kanalwechsel erfolgt.
Die vorgemerkten achtstelligen Einrichtungscodes und Speicherhinweise auf der
Übersicht sind nicht Bestandteil dieser Testversion.

OTA-Datei für bestehende Uhr; **Factory-Datei ausschließlich für destruktive
USB-Neuinstallation ab 0x0, niemals OTA**. Anleitung: `MATRIX_2_1_0_BETA_2.md`.

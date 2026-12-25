# ChaosUhr 2.1.0-beta.1 – ESP32-Matrixgrößen

**ESP32-WROOM-32, klassisches `esp32dev`, 4 MiB Flash.**
Vorabversion mit ausstehenden Hardwaretests. Keine Wemos-Firmware in diesem Release.

- Einstellbare Gesamtbreite/-höhe (je 8–32), bis 512 WS2812B/GRB-LEDs.
- Vorlagen 20×15, 32×16 und 16×32; Unterstützung verketteter gleich großer
  Module, zum Beispiel zwei 16×16 oder zwei 32×8.
- Modulreihenfolge/Startpunkt/Zickzack/abwechselnde Drehung sowie die bisherige
  separate Pixelverdrahtung innerhalb der Module.
- Nummerierte lokale Vorschau mit erster/letzter LED; Entwürfe bleiben beim
  Menüwechsel erhalten. Gespeicherte aktive Werte werden gesondert angezeigt.
- Bestehende 20×15-Uhrbilder und Animationen werden wahlweise flächenfüllend
  oder mit erhaltenem Seitenverhältnis auf die physische Matrix projiziert.
  **Keine native größere Zeichenfläche oder neuen 32×16-Animationsdateien.**
- Separate atomare 20-Byte-LittleFS-Konfiguration, geschützte API, bewusster
  Neustart bei Änderung und automatische Erreichbarkeitsprüfung/Seitenneuladung.
  Die Anmeldung selbst bleibt manuell; kein Passwort wird gespeichert.

Bestehende Nacht-/MQTT-/Wetter-/Sensor-/Animationslogik, Backupformat 4,
EEPROM/Credentials und Partitionen bleiben erhalten. Matrixhardware ist wie
der Datenpin nicht Teil des Backups; Werte separat notieren. Keine automatische
Formatierung. Unveränderte Strombegrenzung kann bei 512 LEDs stärker dimmen.

**Factory-BIN:** ausschließlich destruktive vollständige USB-Neuinstallation
ab **0x0**, überschreibt alle vier MiB einschließlich persönlicher Einstellungen.
Niemals Factory als OTA-Datei verwenden. Für laufende Geräte nur die ESP32-OTA-BIN.

**Hardwaretest ausstehend:** konkrete Matrix-/Modulverdrahtung, alle 512 LEDs,
Versorgung, Neustart/Persistenz nach Stromtrennung, WLAN/MQTT, beide OTA-Slots,
Admin-Anmeldung sowie Last-/Langzeitbetrieb. Alle bisherigen Matrix-Browsertests
verwenden eine simulierte Uhr; daraus folgt keine Hardwarefreigabe.
Andere ESP32-Familien, HUB75 und RGBW sind nicht mit diesem Build bestätigt.

Nur der **ESP32-Preview-Kanal** wird nach ausdrücklicher Nutzerfreigabe aktiviert.
Wemos-Preview bleibt 2.0.12-beta.3; beide Stable-Kanäle und Latest bleiben 2.0.11.
Die erste Installation nutzt die GUI der bisherigen Firmware.

[Anleitung, technische Prüfung, Screenshots und Hardwaretestplan](MATRIX_2_1_0_BETA_1.md).

[Veröffentlichung und öffentliche Downloads](VEROEFFENTLICHUNG_2_1_0_BETA_1.md).

Bei einer fabrikneuen 16×32-/32×16-Installation ist zunächst die kompatible
20×15-Standardkonfiguration aktiv. Der Setupcode auf der anders verdrahteten
Matrix kann dabei verzerrt sein. Für diese Ersteinrichtung den vorhandenen
USB-Setup-Helper verwenden, Admin/WLAN einrichten, LittleFS bewusst initialisieren
und danach die tatsächliche Matrixgröße/Module in der GUI speichern. Kein
automatisches Formatieren und keine offen zugängliche Einrichtung ergänzen.

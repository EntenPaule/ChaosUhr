# ChaosUhr 2.0.12-beta.3 – öffentliches Pre-Release

Gemeinsamer Stand für Wemos D1 mini/ESP8266 und klassischen ESP32-WROOM
(`esp32dev`), 4 MiB Flash. **Als Pre-Release/Preview veröffentlicht; Stable bleibt 2.0.11.**
Neue physische Hardwaretests stehen aus. Keine Geräte wurden verändert.

## Änderungen seit Beta.2

- Neue lokale Weboberfläche mit sechs Bereichen: Übersicht, Anzeige, MQTT,
  Wetter, Netzwerk und System. Feste Desktopnavigation, mobiles Drei-Strich-Menü,
  aufklappbare Boxen, Hell-/Dunkelmodus; ungespeicherte Eingaben bleiben beim
  Bereichswechsel erhalten. Keine externen Frameworks, Schriftarten oder CDNs.
- Format-4-Einstellungssicherungen enthalten alle zehn RGB-Farben einschließlich
  „Standardfarbe“. Import der Formate 1–3 bleibt möglich und lässt Farben
  unverändert. Format 4 benötigt den neuen Importer. Der Import bereitet wie
  bisher zunächst Eingaben vor; die jeweiligen Speichern-Schaltflächen übernehmen
  sie ausdrücklich. EEPROM-/Credentials- und MQTT-Layout bleiben erhalten.
- Firmwareupdate im gleichen Design. Gemessene Download-/HTTP-Übertragungsbytes;
  bei nicht messbarer Länge unbestimmte Anzeige. Firmwareprüfung und Neustart
  haben keine erfundene Prozentanzeige. Erreichbarkeit, neue Bootkennung und
  Zielversion werden abgefragt; nach nötiger Anmeldung lädt die Übersicht die
  neue Oberfläche automatisch. Keine automatischen Upload-Wiederholungen.
- Statische Webressourcen einschließlich Ersteinrichtungsseite werden auf beiden
  Plattformen beim Build gzip-komprimiert. Keine laufende Kompression im ESP,
  keine Partitionierungsänderung. OTA-Validatoren und Zugriffsschutz bleiben.

Die geplante Versionsauswahl und automatischen Downgrades entfallen vollständig.
Es gibt weiterhin nur Stable/Preview und die manuelle OTA-BIN-Installation.
Kein zusätzliches Manifest und kein Release-Katalog.

## Installation und Grenzen

- Wemos: ausschließlich Wemos-OTA-BIN. ESP32: OTA-BIN für laufende passende
  Installation. **ESP32-Factory-BIN nur für bewusst destruktive USB-Neuinstallation
  ab 0x0: überschreibt die gesamten 4 MiB einschließlich gespeicherter Daten.
  Niemals Factory über OTA installieren.**
- Vorher Einstellungen und eigene `.chaos`-Animationen separat sichern.
  LittleFS/WLAN/Admin werden bei passendem OTA-Layout nicht formatiert.
- Die erste Installation aus älterer Firmware verwendet deren bisherige
  Updateoberfläche. Der neue Ablauf ist erst in Beta.3 enthalten.
- Die automatische Bestätigung benötigt JavaScript, Browser-Sitzungsspeicher und
  eine neue Firmware mit Bootkennung. HTTP bleibt auf vertrauenswürdige lokale
  Netze beschränkt. Keine Passwörter, Cookies oder Tokens im Browserspeicher.
- Neustartprüfung bis 120 Sekunden; Anmeldung kann erforderlich sein. Bei Timeout
  erneut nur die Erreichbarkeit prüfen. Bei manuell installierter alter Firmware
  ohne diese Bestätigung gegebenenfalls die Übersicht über den angebotenen Link
  neu öffnen und die dort angezeigte Version prüfen. Kein Erfolg wird erfunden.
- ESP32-USB-Ersteinrichtung, WLAN-Persistenz, beide realen OTA-Slots und Updates
  unter echten Netzwerk-/Strombedingungen erneut testen. Browserprüfungen mit
  simulierter Uhr sind keine Hardwaretests.
- Setup unverändert: Wemos dreimal RESET, ESP32 dreimal BOOT im laufenden Betrieb,
  innerhalb zehn Sekunden. Kein Werksreset.

Ressourcen, Prüfsummen und Testplan stehen im
[Entwicklungsbericht](ENTWICKLUNG_2_0_12_BETA_3.md).

[Veröffentlichungsbericht und öffentliche Prüfergebnisse](VEROEFFENTLICHUNG_2_0_12_BETA_3.md).

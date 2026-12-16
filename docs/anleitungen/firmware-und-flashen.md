# Firmware auswählen und flashen

Lade die BIN aus den **Assets** des [stabilen GitHub-Releases](https://github.com/EntenPaule/ChaosUhr/releases/latest) oder eines bewusst gewählten [Pre-Releases](https://github.com/EntenPaule/ChaosUhr/releases). Das GitHub-Archiv „Source code“ ist keine fertige Firmware.

| Ausgangslage | Richtige Datei | Installationsweg |
|---|---|---|
| Wemos D1 mini, neu | `…-esp8266.bin` | USB, Schreibadresse `0x0` |
| Wemos D1 mini, ChaosUhr läuft | `…-esp8266.bin` | OTA über die Weboberfläche |
| Klassischer ESP32, neu oder bewusst komplett neu aufsetzen | `…-esp32-factory.bin` | Nur USB, Schreibadresse `0x0` |
| Klassischer ESP32, ChaosUhr mit passendem OTA-Layout läuft | `…-esp32-ota.bin` | OTA über die Weboberfläche |

Die Dateinamen oben verwenden Stable 2.0.11 als Muster. Vergleiche bei einem Preview-Release die Plattform und den Dateityp mit dessen Asset-Liste.

**ESP32-Factory nie über OTA einspielen.** Die Factory-Datei überschreibt per USB den gesamten 4-MiB-Flash. WLAN-Daten, Admin-Zugang, Einstellungen und eigene Animationen gehen dabei verloren. Die ESP32-OTA-Datei ist umgekehrt kein vollständiges Image für ein leeres Board.

## Neu per USB installieren

1. Prüfe Board und Datei anhand der Tabelle. Trenne zum Flashen die LED-Matrix von ihrer Versorgung.
2. Verbinde das Board mit einem USB-Datenkabel. Wähle im Flashprogramm den seriellen Port und den passenden Chip. Verwende bei Bedarf den für dein Board dokumentierten Bootloader-Modus.
3. Schreibe die in der Tabelle genannte USB-Datei bei `0x0`. Starte das Board nach erfolgreichem Schreiben normal neu.
4. Folge der [WLAN-Ersteinrichtung](wlan-und-ersteinrichtung.md). Hinweise zum [ESP32-USB-Setup](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.0.11#downloads-und-installation) stehen beim Release.

## Laufende Uhr aktualisieren

1. Exportiere die Einstellungen als JSON und lade eigene `.chaos`-Dateien separat herunter. Notiere bei Bedarf WLAN-, MQTT- und Pin-Einstellungen: Der JSON-Export sichert sie nicht vollständig.
2. Melde dich im lokalen Webinterface an und öffne das Firmwareupdate. Lade die passende OTA-BIN hoch oder nutze „Auf Updates prüfen“. Aktiviere „Vorabversionen berücksichtigen“ nur, wenn du Preview willst.
3. Bestätige das Update und lass die Uhr in Ruhe neu starten. Melde dich danach mit dem bestehenden Admin-Passwort an und prüfe die angezeigte Version. Wenn die automatische Bestätigung ausbleibt, prüfe erst, ob die Uhr unter ihrer IP erreichbar ist. Lade die BIN nicht blind erneut hoch.

Für ein normales OTA sind Werksreset und LittleFS-Initialisierung nicht nötig. Bei alten Installationen oder einem Downgrade zuerst die [versionsspezifischen Hinweise](https://github.com/EntenPaule/ChaosUhr#vorhandene-uhr-aktualisieren) lesen. Beispielsweise können ältere Versionen nach einer Passwortmigration ungeeignet sein; ein neueres Backupformat lässt sich nicht mit jedem alten Importer öffnen.

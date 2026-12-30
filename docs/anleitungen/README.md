# ChaosUhr 2.0

Eine LED-Uhr für WS2812B-Matrizen mit bis zu 512 LEDs. Die Voreinstellung ist 20 × 15. Sie zeigt Uhrzeit, Datum und Animationen an. Wetter und Sensorwerte kann sie über MQTT empfangen. Die Einstellungen erreichst du im lokalen WLAN über den Browser.

## Loslegen

1. [Hardware auswählen](hardware.md): Wemos D1 mini oder klassischer ESP32-WROOM-32.
2. [Firmware auswählen und flashen](firmware-und-flashen.md): Neuinstallation oder Update einer laufenden Uhr.
3. [WLAN einrichten](wlan-und-ersteinrichtung.md): Setup-WLAN, Admin-Passwort und erste Anmeldung.

Für eine neue Uhr nimm zuerst die [stabile Firmware](https://github.com/EntenPaule/ChaosUhr/releases/latest). Die [Vorabversionen](https://github.com/EntenPaule/ChaosUhr/releases) sind separat gekennzeichnet.

## Bedienung und Technik

- [Anzeige, Animationen und Sicherung](bedienung.md)
- [MQTT, Wetter und Sensoren](mqtt.md)
- [Selbst bauen und HTTP-API](bauen-und-api.md)

## Herkunft

ChaosUhr 2.0 ist ein Fork der ChaosUhr von Micha1986 / oOmicha1986Oo. Die Änderungen an diesem Fork wurden mit OpenAI Codex generiert; ich prüfe den Programmcode nicht Zeile für Zeile. Die Herkunfts- und Lizenzhinweise des Originalprojekts bleiben im Repository erhalten.

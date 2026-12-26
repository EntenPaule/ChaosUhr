# Selbst bauen und HTTP-API

Das Repository mit VS Code und PlatformIO öffnen oder PlatformIO Core verwenden:

```bash
git clone --branch chaosuhr-2.0 https://github.com/EntenPaule/ChaosUhr.git
cd ChaosUhr
pio run -e d1_mini_public
```

Zusätzlich für den klassischen ESP32: `pio run -e esp32dev_public`.

Festgelegte Wemos-Umgebung: ESP8266-Plattform **4.2.1**, Arduino-Core **3.1.2**; ESP32: Plattform **8.0.0**, Arduino-Core **3.3.12**. Gemeinsam FastLED **3.10.9**, WiFiManager **2.0.17**, espMqttClient **1.7.3** und ArduinoJson **7.4.3**; Transportbibliotheken stehen exakt gepinnt in `platformio.ini`. Geprüft mit PlatformIO Core **6.2.0**. Ein privater Secrets-Header ist nicht erforderlich. Ein normaler Build führt keinen Geräte-Upload aus.

Die gebauten Anwendungs-BINs liegen unter `.pio/build/d1_mini_public/firmware.bin` beziehungsweise `.pio/build/esp32dev_public/firmware.bin`. Diese ESP32-Datei ist kein vollständiges USB-Factory-Image. Der [Release v2.0.11](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.0.11) enthält die geprüften fertigen Dateien und Prüfsummen.

Die historischen Paketierskripte für 2.0.10 und ältere Teststufen sind keine allgemeine Anweisung zum Packen neuer Releases. `scripts/package_stable_2_0_11.py` ist der lokale, reproduzierbare Verpackungsschritt für die finalen geprüften 2.0.11-Builds; er lädt selbst nichts hoch und überschreibt keine alten Pakete.

Lokale Tests benötigen Python 3, Node.js, einen C++17-Compiler mit Address-/UndefinedBehaviorSanitizer und OpenSSL-Entwicklungsdateien / `libcrypto`:

```bash
python3 tests/run_host_tests.py --esp32
```

### HTTP-API

Die Weboberfläche verwendet dieselbe API. Die statischen Haupt-/OTA-Seiten zeigen ohne Sitzung das Loginformular; Geräte-APIs verlangen eine gültige Cookie-Sitzung. Schreibende Anfragen benötigen `X-CSRF-Token` aus `GET /api/session`.

| Route | Zweck |
| --- | --- |
| `GET /api/status` | Version, Uhreinstellungen, Zeit-, WLAN- und Speicherstatus |
| `GET /api/effects` | Verfügbare eingebaute und eigene Animationen |
| `GET /api/animations` | Upload-Plätze und Animationsspeicher |
| `GET /api/login`, `POST /api/login`, `POST /api/logout` | Login-Challenge, explizite Anmeldung und serverseitige Abmeldung |
| `GET /api/session` | Sitzungsstatus/CSRF ohne Verlängerung der Inaktivitätsfrist. Ab 2.1.0-beta.3 bei einmaliger Wiederaufnahme neues Cookie und `resumed: true` |
| `GET/POST /api/matrix` | Matrixmaße, Modulreihenfolge und Drehungen ab 2.1.0-beta.3 auf beiden Boards |
| `GET /api/diagnostics` | Geschützte bereinigte Gerätehistorie |
| `GET/POST /api/brightness`, `POST /api/brightness/release` | Helligkeitsrichtlinie, aktiver Status und explizite MQTT-Freigabe |
| `POST /api/settings` | Einstellungen speichern, auch als Teiländerung |
| `GET /api/mqtt` | MQTT-Konfiguration und Verbindungsstatus ohne Passwort |
| `POST /api/mqtt` | Broker, Topics und Sensorplätze speichern |
| `GET /update` | Manuellen und GitHub-Updater öffnen |

Weitere Upload-Routen stehen in der [Animationsdokumentation](../ANIMATIONEN_FORMAT.md). MQTT-Datenempfang und Diagnose werden separat über die [MQTT-Konfiguration](../MQTT_2_0_10.md) eingerichtet.

[Zur Übersicht](README.md)

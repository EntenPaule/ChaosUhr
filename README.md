# ChaosUhr 2.0

Eine LED-Uhr zum Selberbauen: Uhrzeit, Datum, Animationen, Wetter und Sensorwerte auf einer **20 × 15 WS2812B-Matrix**. Die Uhr wird im Browser im eigenen WLAN eingerichtet und bedient.

**[Stable 2.0.11 herunterladen](https://github.com/EntenPaule/ChaosUhr/releases/latest)** · **[Preview 2.0.12-beta.3 ausprobieren](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.0.12-beta.3)** · [Änderungsverlauf](CHANGELOG.md)

**[Neue ESP32-Matrix-Preview: 2.1.0-beta.1](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.1.0-beta.1)** für ESP32-WROOM-32 mit 4 MiB Flash:
einstellbare physische Matrixgröße und Module bis 512 LEDs, etwa 32×16 oder 16×32.
Die bisherigen 20×15-Inhalte werden angepasst. [Anleitung und Hardwaretestgrenzen](docs/MATRIX_2_1_0_BETA_1.md).
Für Wemos bleibt die Preview bei 2.0.12-beta.3; Stable bleibt 2.0.11.
[Öffentlich geprüfte Downloads und Updatekanal](docs/VEROEFFENTLICHUNG_2_1_0_BETA_1.md).

**[ESP32-Moduldrehung: 2.1.0-beta.2](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.1.0-beta.2)** ergänzt individuelle 0°/90°/180°/270° je Modul, etwa für zwei gedrehte 16×16-Panels. [Bedienung und Hardwaretestgrenzen](docs/MATRIX_2_1_0_BETA_2.md). Nur ESP32-Preview; neue Drehungen auf echter Hardware noch ungetestet. [Veröffentlichungsprüfung](docs/VEROEFFENTLICHUNG_2_1_0_BETA_2.md).

![Anzeige-Einstellungen in der ChaosUhr-Weboberfläche mit Helligkeit und Nachtmodus](docs/previews/2.0.12-beta.3/gui-desktop-dark.png)

*Die neue Weboberfläche in Preview 2.0.12-beta.3 (Beispieldaten). Stable 2.0.11 verwendet noch die bisherige Navigation.*

## Welche Firmware brauche ich?

Für den normalen Betrieb empfehle ich Stable. Die Preview ist zum Ausprobieren neuer Funktionen gedacht.

Die Firmware gibt es für **Wemos D1 mini (ESP8266)** oder **klassischen ESP32-WROOM-32**, jeweils mit **4 MiB Flash**. Die BIN muss zur Hardware passen. Beim normalen Update die passende OTA-Datei verwenden. Die **ESP32-Factory-BIN** ist nur für eine USB-Neuinstallation und überschreibt die vorhandenen Daten.

## Anleitungen

| Thema | Anleitung |
| --- | --- |
| Zusammenbau | [Hardware und Verdrahtung](https://github.com/EntenPaule/ChaosUhr/blob/chaosuhr-2.0/docs/anleitungen/hardware.md) · [Druckvorlagen auf MakerWorld](https://makerworld.com/de/models/46229-chaosuhr) |
| Erste Schritte | [Firmware auswählen und flashen](https://github.com/EntenPaule/ChaosUhr/blob/chaosuhr-2.0/docs/anleitungen/firmware-und-flashen.md) · [WLAN und Anmeldung](https://github.com/EntenPaule/ChaosUhr/blob/chaosuhr-2.0/docs/anleitungen/wlan-und-ersteinrichtung.md) |
| Alltag | [Anzeige, Animationen und Sicherung](https://github.com/EntenPaule/ChaosUhr/blob/chaosuhr-2.0/docs/anleitungen/bedienung.md) · [MQTT, Wetter und Sensoren](https://github.com/EntenPaule/ChaosUhr/blob/chaosuhr-2.0/docs/anleitungen/mqtt.md) |
| Nachschlagen | [Selbst bauen und API](https://github.com/EntenPaule/ChaosUhr/blob/chaosuhr-2.0/docs/anleitungen/bauen-und-api.md) · [Fehlercodes](docs/FEHLERCODES.md) · [ESP32-Hinweise für Stable](docs/BEKANNTE_EINSCHRAENKUNGEN_2.0.11.md) |

## Vorhandene Uhr aktualisieren

Vor dem Update die Einstellungen als JSON und eigene `.chaos`-Dateien separat sichern. Für ältere Versionen oder einen Wechsel vom Original zuerst die [Upgrade-Hinweise](docs/UPGRADE_2_0_10.md) lesen. Preview ist im Updater eine bewusste Auswahl; für Stable bleibt sie aus. [So funktionieren die Update-Kanäle](docs/GITHUB_UPDATES.md).

Weboberfläche und MQTT sind für ein vertrauenswürdiges lokales Netz gedacht. Die Uhr nicht direkt ins Internet freigeben. [Sicherheitsgrenzen](docs/SICHERHEIT_2_0_8.md)

## Herkunft und Lizenz

Fork der [ChaosUhr von Micha1986 / oOmicha1986Oo](https://github.com/oOmicha1986Oo/ChaosUhr). **Die Änderungen dieses Forks wurden mit OpenAI Codex generiert. Ich prüfe den Programmcode nicht Zeile für Zeile.**

[GNU GPLv3](LICENSE) · [Drittanbieter und Herkunft der übernommenen Inhalte](THIRD_PARTY.md)

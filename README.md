# ChaosUhr

Eine LED-Uhr zum Selberbauen: Uhrzeit, Datum, Animationen, Wetter und Sensorwerte auf einer **20 × 15 WS2812B-Matrix**. Die Uhr wird im Browser im eigenen WLAN eingerichtet und bedient.

**[Stable 2.0.11](https://github.com/EntenPaule/ChaosUhr/releases/latest)** · **[Wemos-Preview 2.1.0-beta.3](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.1.0-beta.3)** · **[ESP32-Preview 2.1.0-beta.4](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.1.0-beta.4)** · [Änderungsverlauf](CHANGELOG.md)

## Neu in der Preview

**ESP32 mit mehreren Modulen** – Beta.4 zentriert die Uhrzeit über die gesamte Matrixbreite. Bei 32×16 im Modus „Fläche ausfüllen“ sind links und rechts jeweils zwei Spalten frei. [Teststand und Hinweise zu Beta.4](docs/TEST_2_1_0_BETA_4.md)

Wemos D1 mini und ESP32-WROOM-32 unterstützen bis zu 512 LEDs und einzeln drehbare Module, etwa zwei 16×16-Panels. Bei der Ersteinrichtung zeigt die USB-Konsole den Setup-Code an. Nach einem geplanten Neustart kann derselbe Browser die Anmeldung fortsetzen.

Zum Ausprobieren in der Weboberfläche **Vorabversionen berücksichtigen** aktivieren und **Auf Updates prüfen** wählen. Beim ersten Wechsel von einer älteren Firmware ist noch einmal das Admin-Passwort nötig.

[Einrichtung und offene Hardwaretests](docs/TEST_2_1_0_BETA_3.md) · [OTA-Prüfbericht Beta.3](docs/GITHUB_UPDATES.md#preview-210-beta3) · [Selbst bauen](docs/anleitungen/bauen-und-api.md)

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

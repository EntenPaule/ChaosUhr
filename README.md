# ChaosUhr

Die ChaosUhr zeigt Uhrzeit, Datum, Animationen, Wetter und Sensorwerte auf einer WS2812B-Matrix. Du richtest sie im Browser im lokalen WLAN ein. Die Standardgröße ist 20 × 15 Pixel.

**[Stable 2.1.0 herunterladen](https://github.com/EntenPaule/ChaosUhr/releases/latest)** · [Einrichtung](docs/anleitungen/README.md) · [Änderungsverlauf](CHANGELOG.md)

## Neu in 2.1.0

- **Mehrere Module** lassen sich unter **System → Matrixgröße & Module** zu einer Fläche mit bis zu 512 LEDs zusammensetzen. Jedes Modul kann einzeln gedreht werden. Bei 32 × 16 Pixeln mit „Fläche ausfüllen“ bleiben links und rechts der Uhrzeit je zwei Spalten frei.
- Die Weboberfläche hat eine Navigation für Desktop und Smartphone sowie ein helles und dunkles Design. Du kannst zehn Farben einstellen und im Einstellungsbackup sichern.
- Im Erstsetup zeigt die USB-Konsole den temporären Einrichtungscode an. Nach einem geplanten Neustart kann der gleiche Browser die Sitzung einmal fortsetzen, sofern beide Firmwarestände das unterstützen.

Für das Update im lokalen Webinterface **Auf Updates prüfen** wählen. Die Suche nach Vorabversionen kann ausgeschaltet bleiben. Beim Wechsel von 2.0.11 ist nach dem Neustart eine erneute Anmeldung erforderlich.

[Installation und Teststand](docs/RELEASE_v2.1.0.md) · [Selbst bauen](docs/anleitungen/bauen-und-api.md) · [Alle Releases](https://github.com/EntenPaule/ChaosUhr/releases)

![Anzeige-Einstellungen in der ChaosUhr-Weboberfläche mit Helligkeit und Nachtmodus](docs/previews/2.0.12-beta.3/gui-desktop-dark.png)

*Anzeige-Einstellungen mit Beispieldaten aus der Vorschau 2.0.12-beta.3.*

## Welche Firmware brauche ich?

Für den normalen Betrieb empfehle ich Stable. Die Preview ist zum Ausprobieren neuer Funktionen gedacht.

Die Firmware gibt es für **Wemos D1 mini (ESP8266)** oder **klassischen ESP32-WROOM-32**, jeweils mit **4 MiB Flash**. Die BIN muss zur Hardware passen. Beim normalen Update die passende OTA-Datei verwenden. Die **ESP32-Factory-BIN** ist nur für eine USB-Neuinstallation und überschreibt die vorhandenen Daten.

## Anleitungen

| Thema | Anleitung |
| --- | --- |
| Zusammenbau | [Hardware und Verdrahtung](https://github.com/EntenPaule/ChaosUhr/blob/chaosuhr-2.0/docs/anleitungen/hardware.md) · [Druckvorlagen auf MakerWorld](https://makerworld.com/de/models/46229-chaosuhr) |
| Erste Schritte | [Firmware auswählen und flashen](https://github.com/EntenPaule/ChaosUhr/blob/chaosuhr-2.0/docs/anleitungen/firmware-und-flashen.md) · [WLAN und Anmeldung](https://github.com/EntenPaule/ChaosUhr/blob/chaosuhr-2.0/docs/anleitungen/wlan-und-ersteinrichtung.md) |
| Alltag | [Anzeige, Animationen und Sicherung](https://github.com/EntenPaule/ChaosUhr/blob/chaosuhr-2.0/docs/anleitungen/bedienung.md) · [MQTT, Wetter und Sensoren](https://github.com/EntenPaule/ChaosUhr/blob/chaosuhr-2.0/docs/anleitungen/mqtt.md) |
| Nachschlagen | [Selbst bauen und API](https://github.com/EntenPaule/ChaosUhr/blob/chaosuhr-2.0/docs/anleitungen/bauen-und-api.md) · [Fehlercodes](docs/FEHLERCODES.md) · [ESP32-Hinweise zu 2.0.11](docs/BEKANNTE_EINSCHRAENKUNGEN_2.0.11.md) |

## Vorhandene Uhr aktualisieren

Vor dem Update die Einstellungen als JSON und eigene `.chaos`-Dateien separat sichern. Für ältere Versionen oder einen Wechsel vom Original zuerst die [Upgrade-Hinweise](docs/UPGRADE_2_0_10.md) lesen. Preview ist im Updater eine bewusste Auswahl; für Stable bleibt sie aus. [So funktionieren die Update-Kanäle](docs/GITHUB_UPDATES.md).

Weboberfläche und MQTT sind für ein vertrauenswürdiges lokales Netz gedacht. Die Uhr nicht direkt ins Internet freigeben. [Sicherheitsgrenzen](docs/SICHERHEIT_2_0_8.md)

## Herkunft und Lizenz

Fork der [ChaosUhr von Micha1986 / oOmicha1986Oo](https://github.com/oOmicha1986Oo/ChaosUhr). **Die Änderungen dieses Forks wurden mit OpenAI Codex generiert. Ich prüfe den Programmcode nicht Zeile für Zeile.**

[GNU GPLv3](LICENSE) · [Drittanbieter und Herkunft der übernommenen Inhalte](THIRD_PARTY.md)

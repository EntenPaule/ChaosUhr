# ChaosUhr 2.0.12-beta.2

Gemeinsame Vorabversion für beide Plattformen.
Wemos D1 mini / ESP8266 und klassischer ESP32-WROOM (`esp32dev`), jeweils
4 MiB Flash und 20×15 WS2812B. **Neue physische Hardwaretests stehen aus.**
Veröffentlichung und Preview-Aktivierung ausschließlich nach ausdrücklicher Nutzerfreigabe.

## Vier Änderungen seit Beta.1

1. **Datumspunkte:** Auch die Datumslaufschrift hat jetzt nur eine freie LED vor
   dem Punkt. Gemeinsame Zeichenbreiten korrigieren den Scrollweg; IP-Adressen
   und normale Texte behalten ihre Abstände. Native Vorher-/Nachher-Vorschauen.
2. **Individuelle RGB-Farben:** Color-Picker für Uhrzeit, Datum, Sekundenleiste,
   Wetter, Temperatur, Luftfeuchtigkeit/% und jeden der vier Sensoren. Voller
   RGB-Bereich 0–255. „Standardfarbe“ erhält die bisherigen mehrfarbigen Bilder
   und Label-/Wertfarben. Eigene Sensorfarben haben Vorrang. Animationen,
   globale Helligkeit, MQTT-Helligkeit, Nacht-AUS und Leistungsbegrenzung bleiben.
3. **Numerische Helligkeit:** Tag und Nacht besitzen neben dem Slider ein direktes
   Zahlenfeld, weiterhin 1–100. Synchronisiert, strikt validiert und ohne
   Flash-Schreiben bei jeder Eingabe. MQTT bleibt bei seinem bisherigen 0–100/AUTO.
4. **Dynamische Sensorfelder:** Neue Konfiguration startet mit einem sichtbaren
   Slot, weitere nach plausiblem Topic. Belegte/deaktivierte Slots und Lücken
   bleiben sichtbar, maximale Anzahl vier und feste Nummern unverändert.
   Deaktivieren leert Topic, Entfernen auch Name/Einheit; erst „MQTT speichern“
   übernimmt. Sensorfarben werden separat über „Farben speichern“ übernommen.

Kleine zugehörige GUI-Korrekturen: ausgeblendete Elemente bleiben auch gegenüber
Button-CSS verborgen; Neuladen und Backupimport bereinigen überholte numerische
Gültigkeitsanzeigen. Keine Änderungen an der WLAN-/Setup-Gestenlogik der Beta.1:
Wemos dreimal RESET, ESP32 dreimal BOOT im laufenden Betrieb, jeweils in zehn Sekunden.

## Speicherung und Kompatibilität

Neue Farben separat in `/display-colors.bin`, 44 Byte mit Version und Prüfsumme,
temporär schreiben/zurücklesen/atomar umbenennen. Keine automatischen Schreib-
oder Formatieraktionen beim Upgrade, keine Änderung von EEPROM, 88-Byte-
DeviceCredentials ab Offset 32, MQTT-Dateiformat oder Partitionierung.
Ältere Firmware ignoriert die Farbdatei; zurück auf Beta.2 kann sie wieder gelesen
werden, sofern zwischenzeitlich kein Werksreset/Formatieren erfolgt ist.

**Einstellungssicherung bleibt Format 3 und enthält keine neuen Farben.** Alte
Backups 1/2/3 werden weiterhin importiert und ändern gespeicherte Farben nicht.
Temperaturfarbe gilt zusätzlich für Sensoreinheiten C/°C/F/°F, Feuchtefarbe für
Einheit %. Andere Prozentwerte können eine eigene Sensorfarbe erhalten.

## Vorgesehene Release-Dateien

| Asset | Verwendung | Bytes |
| --- | --- | ---: |
| `chaosuhr-2.0.12-beta.2-esp8266.bin` | Wemos-OTA | 746656 |
| `chaosuhr-2.0.12-beta.2-esp32-ota.bin` | Klassischer ESP32, OTA für kompatibles ChaosUhr-Partitionslayout | 1920288 |
| `chaosuhr-2.0.12-beta.2-esp32-factory.bin` | **Destruktive USB-Neuinstallation ab 0x0, überschreibt alle vier MiB einschließlich gespeicherter Daten; niemals OTA** | 4194304 |
| `SHA256SUMS.txt` | Prüfsummen der drei BINs | — |

Vor einem manuellen Update JSON-Einstellungen und eigene `.chaos`-Dateien sichern.
Bei vorhandenen Geräten passende OTA-Datei verwenden; kein Formatieren/Initialisieren
für dieses Update. Nach Neustart erneut mit dem bestehenden Admin-Passwort anmelden.

## Nachweise und Grenzen

82 Host-PASS-Gruppen, beide PlatformIO-Profile erfolgreich; neue Farbdatei und
API gegen Fehler, Auth/CSRF und ungültige Werte geprüft. Native Matrixvorschauen
sowie vollständig nachgebildete Offline-Firefox-GUI auf Desktop und Smartphone.
OTA-/Factory-/Dateiintegrität und Prüfsummen im lokalen Testpaket dokumentiert.
OTA-Dateireserve Wemos 297808 B, ESP32 45792 B, sektorgenau ESP32 45056 B.
Statisches RAM Wemos 52228 B, ESP32 66644 B; kein Laufzeit-Heapnachweis.

Hardware offen: Upgrade von 2.0.11/Beta.1 mit Daten-/Farberhalt, komplette
Stromtrennung, echte RGB-/Datumsausgabe, Nacht/MQTT, Tastengesten, WLAN-Reconnect,
physisches OTA sowie Langzeitbetrieb auf beiden Boards. Frühere ESP32-USB-/
Persistenz-/OTA-Hardwaregrenzen werden nicht als behoben behauptet.
Kein Gerät durch diesen Auftrag angesprochen oder geflasht.

[Entwicklungsbericht und manuelle Tests](ANLEITUNG_2.0.12-beta.2.md) ·
[Roadmap](ROADMAP_2.0.12-beta.2.md). Beta 3 und spätere Funktionen nicht implementiert.
Im Online-Updater ausschließlich für aktivierte Vorabversionssuche vorgesehen. Stable bleibt 2.0.11.

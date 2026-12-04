# ChaosUhr 2.0.12-beta.1

Vorabversion für Wemos D1 mini / ESP8266 und klassischen ESP32-WROOM
(`esp32dev`), jeweils 4 MiB Flash und 20×15 WS2812B. **Kein Stable-Release.
Die neue Beta ist auf beiden Plattformen noch nicht auf echter Hardware geprüft.**

## Vier Änderungen gegenüber 2.0.11

1. **WLAN-Ausfall ohne automatisches Setup:** Eine bereits eingerichtete Uhr
   bleibt bei kurzen und langen WLAN-Ausfällen sowie beim Start ohne erreichbaren
   Access Point im Stationsbetrieb. Wiederverbindung erfolgt asynchron; MQTT
   verwendet die bestehende Wiederverbindungslogik. Zugangsdaten bleiben erhalten.
   Die Ersteinrichtung ohne gespeicherte WLAN-Daten funktioniert weiterhin.
2. **Bewusstes Setup durch Tastengesten:** Wemos: dreimal **RESET innerhalb von
   zehn Sekunden**. ESP32: dreimal **BOOT innerhalb von zehn Sekunden**, erst
   nach dem normalen Start im laufenden Betrieb. Setup ist kein Werksreset und
   löscht keine vorhandenen WLAN-/MQTT-Daten, Einstellungen oder Animationen.
3. **Dezimalpunkt mit einem LED-Abstand:** Gemeinsame Zeichenbreiten für numerische
   Wetter-, Temperatur- und Sensorwerte; Vorzeichen, Zentrierung und Scrollstrecke
   berücksichtigt. Bestehende Datums- und Labelabstände bleiben erhalten.
4. **Deutlicheres Prozentzeichen:** Neues 5×5-Zeichen mit Diagonale und getrennten
   oberen/unteren Bestandteilen. `0%`, `5%`, `45%`, `100%` und `45.5%` passen
   vollständig auf die 20 Spalten. Vorher-/Nachher-Vorschauen liegen im Repository.

## Setup-Gesten und Grenzen

- **Wemos:** Drei kurze Hardware-RESET-Drücke, etwa alle ein bis zwei Sekunden,
  innerhalb eines gesamten Zehn-Sekunden-Fensters. Zähler nur im RTC-RAM.
  Software-/OTA-/Watchdog-/Power-on-Resetgründe werden nicht als Tastendrücke
  gezählt. Reales RTC-/Resetverhalten einschließlich kurzer Versorgungseinbrüche
  muss noch auf Hardware geprüft werden; der SDK-Resetgrund ist keine Messung
  der elektrischen Ursache.
- **ESP32:** BOOT an GPIO0 dreimal drücken und jeweils loslassen; mindestens
  35 ms stabiler Pegel. Ein gehaltenes BOOT zählt nicht mehrfach. Nicht während
  Einschalten oder EN/RESET halten, sonst kann der ROM-Downloadmodus starten.
  EN/RESET wird bewusst nicht gezählt: klassischer ESP32 kann diesen Reset nicht
  zuverlässig vom Einschalten unterscheiden. Zähler ausschließlich im RAM.
- Gesten gelten für bereits eingerichtete, nicht gesperrte Geräte. Das vorhandene
  geschützte Portal endet durch Speichern, Beenden oder Timeout; danach erfolgt
  die Wiederverbindung mit gespeicherten Daten. Ein/doppelter Tastendruck und
  abgelaufene Folgen dürfen kein Setup auslösen.

## Dateien und Installation

| Datei | Verwendung | Bytes |
| --- | --- | ---: |
| `chaosuhr-2.0.12-beta.1-esp8266.bin` | Wemos D1 mini: OTA | 735248 |
| `chaosuhr-2.0.12-beta.1-esp32-ota.bin` | Klassischer ESP32: OTA, kompatibles ChaosUhr-Partitionslayout erforderlich | 1910016 |
| `chaosuhr-2.0.12-beta.1-esp32-factory.bin` | **Destruktive USB-Neuinstallation ab 0x0, überschreibt alle 4 MiB einschließlich gespeicherter Daten. Niemals für OTA!** | 4194304 |
| `SHA256SUMS.txt` | SHA-256 der drei BINs | — |

Vor einem Update JSON-Einstellungen und eigene `.chaos`-Animationen sichern.
Bestehende Geräte mit der passenden OTA-Datei aktualisieren. Kein Formatieren,
Werksreset oder Initialisieren des Animationsspeichers für dieses Update nötig.
Nach Neustart erneut mit dem vorhandenen Admin-Passwort anmelden.
EEPROM-, Credentials-, MQTT- und Backupformat sowie Partitionierung unverändert.
Die BINs sind bytegleich mit den bereits lokal bereitgestellten Beta.1-Testdateien;
nur die Dateinamen entsprechen dem vorhandenen Online-Updatervertrag.

```text
a1a9a5e395c977bb7c44b561ae6f980d969176d90cdd1f987d5ad17fca5c5743  chaosuhr-2.0.12-beta.1-esp8266.bin
938362c776c02f52cc9a5a3f93bd9bb09189babcd56b6c500e477731dda13e4c  chaosuhr-2.0.12-beta.1-esp32-ota.bin
469aec988484c0743766aa4eecc6f7b32c8125c046684144da357397f5ef42cf  chaosuhr-2.0.12-beta.1-esp32-factory.bin
```

## Tests und noch offene Hardwareprüfungen

75 Host-Testgruppen sowie dieselben 75 Gruppen aus dem entpackten Testpaket
bestanden; beide PlatformIO-Profile erfolgreich gebaut. Echte OTA-Validatoren
prüfen passende Firmware, falschen Chip, Factory, Mutation, Kürzung und falsche
Prüfsumme. ESP32-Factory-Komponenten, Partitionstabelle und Offsets geprüft.
Keine zusätzlichen Firmwareänderungen oder neuen Builds für die Veröffentlichung.

OTA-Dateireserve Wemos: 309216 B; ESP32: 56064 B, sektorgenau 53248 B.
Statisches RAM Wemos 51948/81920 B, ESP32 66604/327680 B; keine Laufzeitmessung.

**Ausstehend auf beiden Boards:** WLAN-Ausfall/Offline-Start, echte WLAN-/MQTT-
Wiederverbindung, Tastengesten einschließlich negativer Reset-/Stromtests,
Zugangsdatenpersistenz, reale Matrixdarstellung und Langzeit-/OTA-Tests.
Frühere ESP32-Hardwaretests für WLAN/MQTT und Online/Offline sind kein Nachweis
für diese Beta; USB-Ersteinrichtung, OTA und Persistenz bleiben nicht vollständig
bestätigt. Kein Gerät wurde für die Vorbereitung angesprochen oder geflasht.
Ohne WLAN/NTP nach vollständiger Stromtrennung kann keine neue korrekte Uhrzeit
ermittelt werden. Ein erster kontrollierter Beta-Hardwaretest wird empfohlen;
keine Produktionsfreigabe aus Hosttests ableiten.

[Entwicklungsbericht und Testablauf](https://github.com/EntenPaule/ChaosUhr/blob/v2.0.12-beta.1/docs/ENTWICKLUNG_2_0_12_BETA_1.md) ·
[Matrix-Vorschauen](https://github.com/EntenPaule/ChaosUhr/blob/v2.0.12-beta.1/docs/previews/2.0.12-beta.1/matrix.png) ·
[Roadmap](https://github.com/EntenPaule/ChaosUhr/blob/v2.0.12-beta.1/docs/ROADMAP_2_0_12.md).

Im Online-Updater ist diese Beta ausschließlich über „Vorabversionen
berücksichtigen“ vorgesehen. Stable bleibt 2.0.11. RGB-Farbauswahl, dynamische
Sensorfelder und Versionsauswahl/Downgrade sind nicht Teil dieser Beta.

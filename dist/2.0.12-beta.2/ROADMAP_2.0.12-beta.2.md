# Lokale Roadmap ChaosUhr 2.0.12

Ausgang: 2.0.11 Stable, öffentlicher Quellstand
`7c191dc08e2e8150c347f3540683d914a2403b71`.
Beta 1 ist veröffentlicht; Beta 2 ist lokal implementiert und zur Prüfung vorbereitet.
Keine Veröffentlichungs- oder Gerätefreigabe für Beta 2.

| Stufe | Inhalt | Stand |
| --- | --- | --- |
| 2.0.12-beta.1 | WLAN-Ausfall ohne automatisches Setup bei vorhandenen Zugangsdaten; Wemos dreimal Reset, klassischer ESP32 nach ausdrücklicher Nutzerentscheidung dreimal BOOT; Dezimalpunkt und Prozentzeichen | Veröffentlichtes Pre-Release; neue vollständige Hardwaretests bleiben offen |
| 2.0.12-beta.2 | Datumskorrektur; individuelle RGB-Farben je Anzeigebereich/MQTT-Sensor; numerische Helligkeit; dynamische Sichtbarkeit der weiterhin vier Sensor-Slots | Lokal umgesetzt, automatisiert geprüft; Hardwaretests und Veröffentlichungsfreigabe offen |
| 2.0.12-beta.3 | Firmware-Versionsauswahl, bewusstes Upgrade/Downgrade und Einbindung in plattformspezifische OTA-Manifeste | Geplant, nicht implementiert |
| 2.0.12 Stable | Hardwaretests, Fehlerkorrektur, Stabilisierung und Veröffentlichung nach ausdrücklicher Freigabe | Ausstehend |

## Architekturentscheidungen in Beta 1

- Pixelpositionen und Zeichenbreiten liegen zentral in `text_render.h`. Der
  Aufrufer liefert wie bisher seine Farbe über einen kleinen Callback; keine
  gespeicherte Farbverwaltung, Heapobjekte oder zukünftigen RGB-Felder ergänzt.
- EEPROM, 88-Byte-DeviceCredentials ab Offset 32, MQTT-Konfiguration und
  Backupformat bleiben unverändert. Spätere neue Farb-/Sensoroptionen benötigen
  dann eine bewusst entworfene kompatible Speicherung; keine reservierten
  Bytes, Platzhalterdateien oder ungenutzten Migrationspfade in Beta 1. Beta 2
  verwendet dafür eine eigenständige 44-Byte-LittleFS-Datei; die alten Layouts
  und das Backupformat bleiben unverändert.
- Tastengesten sind reine Zustandsautomaten mit getrennten kleinen Boardadaptern.
  Der WLAN-Service entscheidet über fehlende Konfiguration bzw. ausdrückliches
  Setup. Setup ist kein Werksreset und verändert keine vorhandenen MQTT-Daten.
- OTA-Validatoren, Versionsvergleich, Stable-/Preview-Kanäle und CI bleiben
  funktional unverändert. Beta 3 erweitert später die vorhandene Infrastruktur,
  nicht einen parallel eingeführten zweiten Updater.
- MQTT-TLS, Gaming-Fork, GitHub-Wiki und CI/CD-Umbau sind nicht Teil dieser Beta.

Testergebnisse, Ressourcen und manuelle Prüfungen:
[Entwicklungsbericht Beta 1](https://github.com/EntenPaule/ChaosUhr/blob/v2.0.12-beta.1/docs/ENTWICKLUNG_2_0_12_BETA_1.md).

Beta-2-Ergebnisse und Testplan: [Entwicklungsbericht](ANLEITUNG_2.0.12-beta.2.md).

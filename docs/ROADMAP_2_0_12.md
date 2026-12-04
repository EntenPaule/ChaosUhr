# Lokale Roadmap ChaosUhr 2.0.12

Ausgang: 2.0.11 Stable, öffentlicher Quellstand
`7c191dc08e2e8150c347f3540683d914a2403b71`.
Nur Beta 1 ist implementiert. Keine neue Veröffentlichungs- oder Gerätefreigabe.

| Stufe | Inhalt | Stand |
| --- | --- | --- |
| 2.0.12-beta.1 | WLAN-Ausfall ohne automatisches Setup bei vorhandenen Zugangsdaten; Wemos dreimal Reset, klassischer ESP32 nach ausdrücklicher Nutzerentscheidung dreimal BOOT; Dezimalpunkt und Prozentzeichen | Lokal implementiert, automatisiert geprüft; Hardwaretest offen |
| 2.0.12-beta.2 | Individuelle RGB-Farben je Anzeigebereich/MQTT-Sensor; numerische Helligkeitsanzeige und direkte Eingabe; dynamisch erweiterbare MQTT-Sensorfelder | Geplant, nicht implementiert |
| 2.0.12-beta.3 | Firmware-Versionsauswahl, bewusstes Upgrade/Downgrade und Einbindung in plattformspezifische OTA-Manifeste | Geplant, nicht implementiert |
| 2.0.12 Stable | Hardwaretests, Fehlerkorrektur, Stabilisierung und Veröffentlichung nach ausdrücklicher Freigabe | Ausstehend |

## Architekturentscheidungen in Beta 1

- Pixelpositionen und Zeichenbreiten liegen zentral in `text_render.h`. Der
  Aufrufer liefert wie bisher seine Farbe über einen kleinen Callback; keine
  gespeicherte Farbverwaltung, Heapobjekte oder zukünftigen RGB-Felder ergänzt.
- EEPROM, 88-Byte-DeviceCredentials ab Offset 32, MQTT-Konfiguration und
  Backupformat bleiben unverändert. Spätere neue Farb-/Sensoroptionen benötigen
  dann eine bewusst entworfene kompatible Speicherung; jetzt keine reservierten
  Bytes, Platzhalterdateien oder ungenutzten Migrationspfade.
- Tastengesten sind reine Zustandsautomaten mit getrennten kleinen Boardadaptern.
  Der WLAN-Service entscheidet über fehlende Konfiguration bzw. ausdrückliches
  Setup. Setup ist kein Werksreset und verändert keine vorhandenen MQTT-Daten.
- OTA-Validatoren, Versionsvergleich, Stable-/Preview-Kanäle und CI bleiben
  funktional unverändert. Beta 3 erweitert später die vorhandene Infrastruktur,
  nicht einen parallel eingeführten zweiten Updater.
- MQTT-TLS, Gaming-Fork, GitHub-Wiki und CI/CD-Umbau sind nicht Teil dieser Beta.

Testergebnisse, Ressourcen und manuelle Prüfungen:
[Entwicklungsbericht Beta 1](ENTWICKLUNG_2_0_12_BETA_1.md).

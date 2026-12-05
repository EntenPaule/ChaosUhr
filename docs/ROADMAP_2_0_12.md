# Lokale Roadmap ChaosUhr 2.0.12

Ausgang: 2.0.11 Stable, öffentlicher Quellstand
`7c191dc08e2e8150c347f3540683d914a2403b71`.
Beta 1 und Beta 2 sind veröffentlichte Vorabversionen. Beta 3 ist nur geplant.
Keine neue Firmwareentwicklung oder Gerätefreigabe durch den Veröffentlichungsauftrag.

| Stufe | Inhalt | Stand |
| --- | --- | --- |
| 2.0.12-beta.1 | WLAN-Ausfall ohne automatisches Setup bei vorhandenen Zugangsdaten; Wemos dreimal Reset, klassischer ESP32 nach ausdrücklicher Nutzerentscheidung dreimal BOOT; Dezimalpunkt und Prozentzeichen | Veröffentlichtes Pre-Release; neue vollständige Hardwaretests bleiben offen |
| 2.0.12-beta.2 | Datumskorrektur; individuelle RGB-Farben je Anzeigebereich/MQTT-Sensor; numerische Helligkeit; dynamische Sichtbarkeit der weiterhin vier Sensor-Slots | Als Pre-Release/Preview veröffentlicht und öffentlich geprüft; Hardwaretests offen |
| 2.0.12-beta.3 | Firmware-Versionsauswahl, bewusstes Upgrade/Downgrade, plattformspezifische OTA-Manifeste sowie individuelle RGB-Farben im Backup/Restore bei weiter kompatiblem Import bestehender Backups | Geplant, nicht implementiert |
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
[Entwicklungsbericht Beta 1](ENTWICKLUNG_2_0_12_BETA_1.md).

Beta-2-Ergebnisse und Testplan: [Entwicklungsbericht](ENTWICKLUNG_2_0_12_BETA_2.md).

## Memo für Beta 3 (2026-12-05)

Individuelle RGB-Farbeinstellungen sollen künftig Teil der Backup-/Restore-Funktion
sein. Bestehende Backups müssen weiterhin kompatibel importierbar bleiben. In
Beta.2 bleibt Format 3 unverändert und enthält keine Farben; keine Beta.3-
Implementierung oder Formatänderung durch diesen Veröffentlichungsauftrag.

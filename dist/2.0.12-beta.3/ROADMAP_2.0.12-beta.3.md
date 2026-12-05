# Lokale Roadmap ChaosUhr 2.0.12

Ausgang: 2.0.11 Stable, öffentlicher Quellstand
`7c191dc08e2e8150c347f3540683d914a2403b71`.
Beta 1 und Beta 2 sind veröffentlichte Vorabversionen. Beta 3 wird ausschließlich lokal vorbereitet.
Keine neue Firmwareentwicklung oder Gerätefreigabe durch den Veröffentlichungsauftrag.

| Stufe | Inhalt | Stand |
| --- | --- | --- |
| 2.0.12-beta.1 | WLAN-Ausfall ohne automatisches Setup bei vorhandenen Zugangsdaten; Wemos dreimal Reset, klassischer ESP32 nach ausdrücklicher Nutzerentscheidung dreimal BOOT; Dezimalpunkt und Prozentzeichen | Veröffentlichtes Pre-Release; neue vollständige Hardwaretests bleiben offen |
| 2.0.12-beta.2 | Datumskorrektur; individuelle RGB-Farben je Anzeigebereich/MQTT-Sensor; numerische Helligkeit; dynamische Sichtbarkeit der weiterhin vier Sensor-Slots | Als Pre-Release/Preview veröffentlicht und öffentlich geprüft; Hardwaretests offen |
| 2.0.12-beta.3 | Zehn RGB-Farben einschließlich Standardmodus im Backupformat 4; Import 1–3 ohne Farbänderung; lokale responsive GUI mit Navigation/Hell-Dunkel; integrierter OTA-Ablauf mit gemessenen Bytezahlen, Neustart- und Versionsprüfung | Lokal implementiert und geprüft, Hardwaretests und Veröffentlichungsfreigabe offen |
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
  funktional unverändert. Beta 3 nutzt dieselben beiden Stable-/Preview-Kanäle. Keine Versionsliste, keine zusätzlichen OTA-Manifeste und kein automatisches Downgrade. Manuelle BIN-Installation bleibt erhalten.
- MQTT-TLS, Gaming-Fork, GitHub-Wiki und CI/CD-Umbau sind nicht Teil dieser Beta.

Testergebnisse, Ressourcen und manuelle Prüfungen:
[Entwicklungsbericht Beta 1](https://github.com/EntenPaule/ChaosUhr/blob/v2.0.12-beta.1/docs/ENTWICKLUNG_2_0_12_BETA_1.md).

Beta-2-Ergebnisse und Testplan: [Entwicklungsbericht](https://github.com/EntenPaule/ChaosUhr/blob/v2.0.12-beta.2/docs/ENTWICKLUNG_2_0_12_BETA_2.md).

## Geänderter Auftrag Beta 3 (2026-12-05)

Die Versionsauswahl und automatischen Downgrades entfallen vollständig.
Die ursprünglich für Beta 4 vorgesehene GUI wird in Beta 3 umgesetzt.
Neue Backups verwenden Format 4; alte Formate 1–3 bleiben importierbar und
verändern vorhandene Farben nicht. Keine Änderung der EEPROM-/Credentials-
oder MQTT-Konfigurationslayouts und keine Partitionierungsänderung.
Keine weiteren Funktionen für Beta 4 begonnen.

Details und offene Hardwaretests: [Beta-3-Bericht](ANLEITUNG_2.0.12-beta.3.md).

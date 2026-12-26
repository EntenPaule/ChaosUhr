# Lokale Roadmap ChaosUhr 2.0.12

Ausgang: 2.0.11 Stable, öffentlicher Quellstand
`7c191dc08e2e8150c347f3540683d914a2403b71`.
Beta 1 und Beta 2 sind veröffentlichte Vorabversionen. Beta 3 ist nach ausdrücklicher Freigabe als Pre-Release/Preview veröffentlicht.
Keine weiteren Firmwareänderungen oder Gerätefreigabe durch diesen Veröffentlichungsauftrag.

| Stufe | Inhalt | Stand |
| --- | --- | --- |
| 2.0.12-beta.1 | WLAN-Ausfall ohne automatisches Setup bei vorhandenen Zugangsdaten; Wemos dreimal Reset, klassischer ESP32 nach ausdrücklicher Nutzerentscheidung dreimal BOOT; Dezimalpunkt und Prozentzeichen | Veröffentlichtes Pre-Release; neue vollständige Hardwaretests bleiben offen |
| 2.0.12-beta.2 | Datumskorrektur; individuelle RGB-Farben je Anzeigebereich/MQTT-Sensor; numerische Helligkeit; dynamische Sichtbarkeit der weiterhin vier Sensor-Slots | Als Pre-Release/Preview veröffentlicht und öffentlich geprüft; Hardwaretests offen |
| 2.0.12-beta.3 | Zehn RGB-Farben einschließlich Standardmodus im Backupformat 4; Import 1–3 ohne Farbänderung; lokale responsive GUI mit Navigation/Hell-Dunkel; integrierter OTA-Ablauf mit gemessenen Bytezahlen, Neustart- und Versionsprüfung | Als Pre-Release/Preview veröffentlicht und öffentlich geprüft; praktische Hardwaretests offen |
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
[Entwicklungsbericht Beta 1](ENTWICKLUNG_2_0_12_BETA_1.md).

Beta-2-Ergebnisse und Testplan: [Entwicklungsbericht](ENTWICKLUNG_2_0_12_BETA_2.md).

## Geänderter Auftrag Beta 3 (2026-12-05)

Die Versionsauswahl und automatischen Downgrades entfallen vollständig.
Die ursprünglich für Beta 4 vorgesehene GUI wird in Beta 3 umgesetzt.
Neue Backups verwenden Format 4; alte Formate 1–3 bleiben importierbar und
verändern vorhandene Farben nicht. Keine Änderung der EEPROM-/Credentials-
oder MQTT-Konfigurationslayouts und keine Partitionierungsänderung.
Keine weiteren Funktionen für Beta 4 begonnen.

Details und offene Hardwaretests: [Beta-3-Bericht](ENTWICKLUNG_2_0_12_BETA_3.md).

## Nächster Funktionsstand 2.1.0-beta.1 (ESP32, 2026-12-25)

Einstellbare physische Matrixgröße und Modulanordnung bis 512 LEDs für den
ESP32-WROOM-32, insbesondere 32×16/16×32. Bestehende logische 20×15-Inhalte
werden an die Ausgabe angepasst. Lokale Implementierung/Tests und ESP32-
Pre-Release einschließlich Factory und ESP32-Preview ausdrücklich beauftragt.
Wemos-Preview und beide Stable-Kanäle bleiben unverändert. Physische Hardwaretests
stehen aus. [Anleitung und Testplan](MATRIX_2_1_0_BETA_1.md).

2.1.0-beta.1 nach Nutzerfreigabe als ESP32-Pre-Release und ausschließlich ESP32-Preview
veröffentlicht und öffentlich geprüft; [Bericht](VEROEFFENTLICHUNG_2_1_0_BETA_1.md).
Praktische Hardwaretests bleiben offen, keine weitere Beta begonnen.

## Memo für die nächste Version (2026-12-26)

Vom Nutzer festgelegt, noch nicht implementiert:

- Das zufällige Passwort für das temporäre Setup-WLAN wird von zwölf auf
  **acht Ziffern** verkürzt. Acht Zeichen erfüllen die Mindestlänge des
  geschützten WLANs. Dies betrifft nicht das Admin-Passwort.
- Bei der Umsetzung Firmware, USB-Setup-Helper, GUI-Texte, Anleitungen und
  Tests gemeinsam auf die neue Länge abstimmen.
- Bestehende Schutzmaßnahmen der Ersteinrichtung erhalten. Bereits veröffentlichte
  Firmwaredateien und dazugehörige Artefakte nicht nachträglich verändern.

- Speicherstatus und **„Datenspeicher einrichten“ direkt auf die Übersicht**
  verschieben, damit der Schritt nach Anmeldung bei der Ersteinrichtung sofort
  sichtbar ist und nicht unter Animationen gesucht werden muss.
- Automatische Initialisierung für einen zuverlässig als vollständig leer/gelöscht
  erkannten Speicher prüfen. Vorher tatsächliche Partition, Flashgrenzen und
  Leerzustand validieren. Ein Mountfehler oder FS-001 allein ist keine Grundlage
  für eine automatische Formatierung. Belegte, beschädigte oder unklare
  Speicherzustände weiterhin nur nach ausdrücklicher Datenverlustbestätigung
  initialisieren; vorhandene Einstellungen und Dateien erhalten.
- Übersicht nach erfolgreicher Einrichtung aktualisieren und den Einrichtungsschritt
  nicht mehr als offen anzeigen. Automatik erst nach Prüfung ihrer technischen
  Sicherheit als umsetzbar zusagen.

Dieses Memo startet keine neue Firmwareversion und ist keine Freigabe für
Builds, Veröffentlichung, Kanaländerung oder Gerätezugriff.

## Lokale Ergänzung 2.1.0-beta.2 (2026-12-26)

- Individuelle ESP32-Moduldrehung in 90°-Schritten implementiert; Hardwaretests offen.
- Nach Nutzerfreigabe am 26.12.2026 als Pre-Release und ausschließlich ESP32-Preview öffentlich geprüft; keine Geräteaktionen.
- Achtstelliger Setupcode, Webflasher und Speichereinrichtung auf der Übersicht
  bleiben getrennte zukünftige Aufgaben.

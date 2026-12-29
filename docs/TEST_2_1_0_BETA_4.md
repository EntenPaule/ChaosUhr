# ChaosUhr 2.1.0-beta.4 – ESP32-Preview

Stand 29.12.2026 für Wemos D1 mini und klassischen ESP32-WROOM-32 mit 4 MiB Flash.
Basis ist der geprüfte Branch `chaosuhr-2.0` auf `04fe9c7`. Nach der lokalen Vorbereitung wurde die freigegebene ESP32-Testuhr per OTA
aktualisiert. Die Vorschau für Wemos bleibt bei Beta.3. Beide Stable-Kanäle bleiben bei 2.0.11.

## Uhrzeit und Weboberfläche

Die alte Projektion skalierte die gesamte 20×15-Zeichenfläche einschließlich
der ungleichen Ränder. Bei zwei 16×16-Modulen meldete Christian links drei
freie Spalten und rechts eine. Im Hosttest mit der bisherigen Firmwarelogik
ergab sich bei 00:00 links ein Abstand von vier Spalten und rechts von einer.
Die exakte Abweichung am Gerät ließ sich damit nicht reproduzieren.

`drawClock()` markiert jetzt nur das aktuelle Uhrbild. `projectMatrix()` ermittelt
die äußersten leuchtenden Spalten der tatsächlich abgebildeten Uhrzeitzeilen.
Sie skaliert deren gemeinsame Breite auf den gewählten Anzeigebereich, rundet
einmal auf ganze Pixel auf und verteilt den Rest über die Gesamtbreite. Bei
ungerader Restbreite liegt rechts ein Pixel mehr. Erst danach folgt die Zuordnung
zu Modulen, Drehwinkeln und Verdrahtung. Datum und Sekundenleiste werden separat
wie bisher abgebildet. Der nächste Bildwechsel übernimmt keine Verschiebung.

| Ausgabe (Breite × Höhe) | Links frei | Uhrzeit | Rechts frei |
| --- | ---: | ---: | ---: |
| 32×16, Fläche ausfüllen | 2 | 28 | 2 |
| 32×16, proportional | 7 | 18 | 7 |
| Original, 20 Spalten × 15 Zeilen | 2 | 17 | 1 |

Das Original bleibt pixelgleich. 512 LEDs bleiben die Obergrenze.
Die Weboberfläche zeigt unten „Made by EntenPaule“ und einen Link zum
[Projekt](https://github.com/EntenPaule/ChaosUhr). Die Seite lädt keine
GitHub-Ressourcen für den Footer. Der Link öffnet sich erst nach einem Klick
in einem neuen Tab ohne Übermittlung der lokalen Seitenadresse.

## Prüfungen ohne Hardware

Der Wemos-Build dient ausschließlich der lokalen Kompatibilitätsprüfung.
Die Release-Dateien für Beta.4 sind nur für ESP32 bestimmt.

- `python3 tests/run_host_tests.py --esp32` bestand mit 91 Testgruppen, darunter
  MQTT, Sensoren, Animationen, Einstellungen, Anmeldung und OTA.
- `tests/test_clock_center.cpp.in` verwendet den echten Uhrzeit-Renderer und
  die Ausgabe aus `src/main.cpp`. 453 Gesamtgrößen, 6.763 gültige Aufteilungen
  in mindestens zwei Module, beide Skalierungen und alle vier Drehwinkel
  ergeben 54.104 Prüfbilder. Start, Reihenfolge, Zickzack und Wechseldrehung
  variieren. Die Prüfung deckt nicht jede denkbare Kombination voneinander
  unabhängiger Modulwinkel ab. Die Zentrierung geschieht vor dieser Zuordnung.
- Je 1.440 Uhrzeiten mit Doppelpunkt an und aus bei 32×16 mit gedrehtem
  zweitem Modul sowie 20×15 im Original. Zusätzlich schmaler Inhalt,
  leere Zeilen und Wechsel auf ein Bild ohne Uhrzeit.
- Separater Vergleich der Projektion mit dem Tag `v2.1.0-beta.3` ergab
  pixelgleiche Ergebnisse für 14.496 Testbilder ohne Uhrzeit und 8.154
  Wetterbilder aus neun Wetterarten.
- Acht Firefox-Durchläufe mit lokalen Testservern für beide Plattformen,
  einschließlich Mobilansicht, Hell-/Dunkelmodus, Linkziel, Matrixvorschau,
  Speichern und simuliertem Neustart. Vier zusätzliche Prüfungen der Fußzeile
  in der Übersicht mit Beispieldaten.
- Beide OTA-Validatoren akzeptierten die jeweils passende Firmware. Sie
  wiesen die andere Plattform, das Factory-Abbild, geänderte und gekürzte
  Dateien sowie eine falsche SHA-256-Prüfsumme zurück. Die Firmwareversion
  und alle fünf komprimierten Webressourcen wurden in beiden BINs geprüft.
- Das ESP32-Factory-Abbild umfasst 4.194.304 Byte. Bootloader bei `0x1000`,
  Partitionstabelle bei `0x8000`, boot_app0 bei `0xe000` und Anwendung bei
  `0x10000` wurden mit den Builddaten abgeglichen. Der Bytevergleich
  einschließlich der Zwischenräume war erfolgreich.
- Die Buildprofile und die Partitionierung sind unverändert. Beim Wemos gab
  das externe PlatformIO-Skript `elf2bin.py` zwei Python-Syntaxwarnungen zu
  Escape-Sequenzen aus. Der Build lief erfolgreich durch.

| Profil | OTA-Datei (Byte) | Reserve bis zum OTA-Limit (Byte) | Statisches RAM (Byte) |
| --- | ---: | ---: | ---: |
| `d1_mini_public` | 686.000 | 358.464 | 54.868 von 81.920 |
| `esp32dev_public` | 1.950.112 | 15.968 | 68.396 von 327.680 |

Der ESP32 hat noch 12.288 Byte sektorgenaue Reserve. Die RAM-Angaben stammen
aus dem Linker. Freier Heap und Stack im laufenden Betrieb sind offen.

## ESP32-WROOM ohne LED-Matrix · Hardwaretest am 29.12.2026

- Direktes HTTP-OTA mit Admin-Sitzung, CSRF und SHA-256 vom installierten
  Stand 2.1.0-beta.2 auf 2.1.0-beta.4. Drei Übertragungen brachen ab.
  Zweimal meldete die Diagnose OTA-010 und HTTP-002. Beim dritten Versuch
  bestätigte TCP vor dem Abbruch nur rund 24 KiB. AUTH-023 entstand beim
  erneuten Anmelden mit zwei belegten Sitzungsplätzen.
- Nach manueller Stromtrennung startete zunächst weiterhin Beta.2.
  Der Empfang verbesserte sich von −67 auf −44 dBm. Beim erneuten Versuch
  bestätigte der ESP32 den Upload nach 29,3 Sekunden mit HTTP 200.
  Die genaue Ursache der vorigen Abbrüche bleibt offen.
- Automatischer Neustart mit neuer Bootkennung, erneute Anmeldung, Beta.4
  per Status-API bestätigt. WLAN verbunden, LittleFS eingebunden, Uhrzeit
  gültig, Fehlerverlauf leer und stabiler Start bis zur Nachkontrolle bei
  26,5 Sekunden Laufzeit. Farben, Matrixkonfiguration (20×15, GPIO32),
  Anzeigeoptionen und Helligkeitsrichtlinie stimmten vor und nach OTA überein.
  Der ausgelieferte HTML-Code enthielt die neue Fußzeile samt GitHub-Link.
- MQTT war deaktiviert. Der Test umfasst weder den öffentlichen Updatekanal
  noch die visuelle Ausgabe an LEDs. Das zuvor erstellte Testpaket bleibt
  unverändert und dokumentiert den Stand vor diesem Hardwaretest.

## Offene Hardwaretests

Christian bestätigte Uhr und Wetter für seinen bisherigen Stand. Die Sichtprüfung
von Beta.4 an echten Matrizen und der Wemos-Hardwaretest stehen noch aus.

1. Vor dem Test Einstellungen sichern und eigene Animationen separat exportieren.
   Prüfsummen mit `sha256sum -c SHA256SUMS.txt` im Paketordner kontrollieren.
2. Beim manuellen ESP32-Update die Datei mit der Endung `-esp32-ota.bin`
   auswählen. **Die ESP32-Factory-Datei ist ausschließlich für eine vollständige
   USB-Neuinstallation ab 0x0 gedacht. Sie überschreibt den gesamten 4-MiB-Flash.**
3. Nach dem Neustart Version und gespeicherte Einstellungen kontrollieren.
   Bei zwei 16×16-Modulen die gesamte Breite 32 und Höhe 16 einstellen.
   In „Fläche ausfüllen“ über die gesamte Ziffernhöhe je zwei freie Spalten
   prüfen. Den Test bei gedrehtem Modul, proportionaler Ausgabe und im
   Hochformat wiederholen. Auf dem Original müssen es weiter 2 und 1 sein.
4. Blinkenden Doppelpunkt, Datumsdurchlauf, Sekundenleiste, Wetter und
   Animationen im Wechsel prüfen. Bei 512 LEDs WLAN, MQTT, Laufzeitreserve
   und Neustartverhalten beider Boards beobachten.
5. Link in der Übersicht am Handy und Desktop in beiden Designs öffnen.

# ChaosUhr 2.1.0 für Wemos und ESP32

## Welche Datei passt?

| Hardware mit 4 MiB Flash | Webupdate | USB-Neuinstallation ab 0x0 |
|---|---|---|
| Wemos D1 mini, ESP8266 | `chaosuhr-2.1.0-esp8266.bin` | dieselbe BIN |
| Klassischer ESP32-WROOM-32 | `chaosuhr-2.1.0-esp32-ota.bin` | `chaosuhr-2.1.0-esp32-factory.bin` |

**Die ESP32-Factory-BIN überschreibt den gesamten Flash, einschließlich WLAN, Admin-Zugang, Einstellungen und Animationen. Niemals für OTA verwenden.** Für OTA muss das vorhandene Partitionslayout zur ChaosUhr passen.

Vor dem Update die Einstellungen und eigene Animationen sichern. Matrixmaße, Drehungen und Datenpin separat notieren. Im Webinterface **Auf Updates prüfen** und 2.1.0 auswählen. Die Vorabversionssuche kann ausgeschaltet bleiben. Lass die Uhr bis zum automatischen Neustart eingeschaltet. Prüfe danach die Version in der Übersicht. Bei einer älteren Ausgangsversion kann eine neue Anmeldung nötig sein. Falls die Bestätigung ausbleibt, zuerst den Zustand der Uhr prüfen. Bei einem normalen Update sind weder Werksreset noch Initialisierung des Dateisystems nötig.

## Änderungen gegenüber 2.0.11

- **Mehrere Module** mit jeweils eigener Drehung und nummerierter Vorschau unter **System → Matrixgröße & Module**. Beide Achsen unterstützen 8 bis 32 Pixel bei höchstens 512 LEDs. Das logische Bild bleibt 20×15. Auf 32×16 mit „Fläche ausfüllen“ bleiben bei 28 Pixel breiter Uhrzeit beidseitig zwei Spalten frei. Das Original behält die bisherigen Ränder.
- **Weboberfläche** mit getrennter Navigation, mobilem Menü, hellem und dunklem Design, integrierter Updateanzeige und GitHub-Link.
- **Farben und Sicherung** für zehn Farbbereiche. Backupformat 4 enthält auch die Auswahl der Standardfarben. Ältere Formate 1 bis 3 lassen vorhandene Farben unverändert.
- **Einrichtung** mit temporärem Setup-Code über USB im Erstsetup. Bei gespeicherten WLAN-Daten öffnet ein Ausfall allein kein Setup-WLAN. Innerhalb von zehn Sekunden dreimal RESET am Wemos oder im Betrieb dreimal BOOT am ESP32 drücken, um die Einrichtung aufzurufen.
- **Anmeldung** mit einmaliger Sitzungsfortsetzung nach geplanten Neustarts durch OTA oder Hardwareeinstellungen, wenn beide Firmwarestände das unterstützen.
- **MQTT auf dem Wemos** mit angepasster Mindestgröße des freien Speicherblocks. Die Bibliothek prüft diesen Wert auch vor kleinen Status- und Keepalive-Paketen.

## Technische Prüfung

| Profil | OTA-Datei | Dateireserve | Statisches RAM |
|---|---:|---:|---:|
| Wemos | 685.968 B | 358.496 B | 54.852 / 81.920 B |
| ESP32 | 1.949.504 B | 16.576 B | 68.396 / 327.680 B |

Die ESP32-Reserve beträgt sektorgenau 16.384 Byte. Das Factory-Abbild umfasst 4.194.304 Byte. Bootloader, Partitionstabelle, boot_app0 und Anwendung wurden bei 0x1000, 0x8000, 0xe000 und 0x10000 gegen die Builddaten geprüft. Die Prüfsummen aller drei BINs stehen in `SHA256SUMS.txt`.

92 Host-Testgruppen und acht lokale Firefox-Szenarien bestanden. Die Prüfung umfasst die Zentrierung mit 453 Matrixgrößen und 6.763 Modulaufteilungen. Beide OTA-Validatoren prüfen die passenden Images und weisen Gegenplattform, Factory-Datei, Mutation, Kürzung und falsche Prüfsumme ab.

### Hardwaretest auf dem Wemos D1 mini

Beim ersten lokalen Kandidaten wurden mehrfach MQTT-011 und Verbindungsabbrüche beobachtet. espMqttClient 1.7.3 prüft auf dem ESP8266 die Größe des größten zusammenhängenden freien Blocks. Seine 16-KiB-Schwelle blockierte im Hosttest auch kleine Pakete. Beim Wemos wurde sie auf 8 KiB gesetzt. Unterhalb dieser Grenze lehnt die Bibliothek die Zuteilung weiterhin ab. Das ESP32-Profil blieb unverändert.

Der korrigierte Build wurde per OTA auf einem Wemos mit 20×15-Matrix installiert. Übertragung, neuer Start, fortgesetzte Sitzung, Versionsprüfung, Zeit, WLAN, LittleFS und der Vergleich der Einstellungen waren erfolgreich. Im Beobachtungszeitraum von 435 Sekunden blieben MQTT-011 und die zuvor beobachteten Abbrüche aus. Beide Sensorplätze meldeten danach frische Werte. Zum Start wurden drei Nachrichten als MQTT-013 abgewiesen. Die Ursache dafür ist offen. Der Test umfasst keine Langzeitfreigabe.

### Offene Prüfungen

Der ESP32-Build und das Factory-Layout sind technisch geprüft. Für die finale ESP32-Version stehen der reale OTA- und USB-Test, die Persistenz nach Stromtrennung und die Sichtprüfung an gedrehten Modulen aus. Der frühere OTA-Erfolg mit Beta.4 auf einem ESP32 ohne Matrix deckt diese Tests nicht ab.

[Einrichtung und Bedienung](anleitungen/README.md) · [MQTT und Sensorwerte](anleitungen/mqtt.md) · [Release-Dateien](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.1.0)

[Abgeschlossene öffentliche Release- und OTA-Prüfung](VEROEFFENTLICHUNG_2_1_0.md)

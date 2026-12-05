# ChaosUhr 2.0.12-beta.2 – Entwicklungsbericht und Testplan

## Stand und Umfang

Nur lokal implementiert, gebaut und paketiert. Kein Push, Tag, GitHub-Release,
öffentlicher Manifestwechsel, Gerätezugriff, Flashen oder Formatieren.
Ausgang: veröffentlichte Beta.1, unveränderlicher Tag auf `6d2b2e6`;
Arbeitsbasis inklusive Veröffentlichungsdokumentation
`cf3a08578c567d34cde46d47b91bb782be1affaf`. Neuer Checkout
`.pio/dev-2.0.12-beta.2`, Branch `dev/2.0.12-beta.2`, Sicherungsbranch
`backup/before-2.0.12-beta.2-20261205` auf der Basis. Root besitzt weiterhin
kein gültiges eigenes Git-Repository; die überprüften öffentlichen Dateien
werden nach Abschluss kontrolliert synchronisiert. Benutzerdateien bleiben erhalten.

| Aufgabe | Ergebnis |
| --- | --- |
| Datumspunkte | Zentraler expliziter Datumsmodus, eine freie LED, Breite/Scrollweg korrigiert, native Vorschauen |
| RGB-Farben | Zehn Bereiche, Color-Picker/Standardmodus, geschützte API, eigene atomare LittleFS-Datei |
| Numerische Helligkeit | Slider und Zahlenfeld für Tag/Nacht, 1–100, wechselseitige Synchronisation, keine Eingabe-Schreibzugriffe |
| Dynamische Sensorfelder | Weiterhin vier feste Slots, schrittweise Sichtbarkeit, Lücken/Teilkonfiguration, Deaktivieren/Entfernen und eigene Farben |

Beta 3 (Firmwareauswahl/Upgrade/Downgrade) nicht implementiert. Keine Änderung
an MQTT-TLS, Gaming-Fork, Wiki, CI/CD oder Partitionierung.

## Datum und Rendering

Beta.1 reduzierte ausschließlich Dezimalpunkte numerischer Wetter-/Sensorwerte.
Das Datum verwendete absichtlich weiterhin den alten Dreispaltenpunkt und
`strlen * FONT_ADVANCE` für den Scrollweg. Beide Pfade sind jetzt synchron:
`text_render.h` erkennt im ausdrücklich gewählten Datumsmodus Punkte zwischen
Ziffern; Breite und Pixel verwenden denselben Modus. `dateScrollPixels()` arbeitet
mit der echten Pixelbreite. Pro Datum zwei Punkte, daher vier Pixel weniger
Gesamtbreite, z. B. `Samstag 05.12.2026` von 71 auf 67 Pixel.
Datum/Label ohne gültige Uhrzeit, normale Texte und IP-Adressen behalten ihren
bisherigen Modus. Alle sichtbaren Pixel über den vollständigen Scrollzyklus
getestet; keine dauerhaft abgeschnittenen Zeichen.

[Vorher/Nachher PNG](previews/2.0.12-beta.2/date.png) ·
[SVG](previews/2.0.12-beta.2/date.svg) ·
[alle nativen Scrollframes](previews/2.0.12-beta.2/date.json).
Generator `scripts/preview_date_matrix.py`: kompilierter Beta.1-Renderer gegen
aktuellen Renderer, keine nachgezeichnete Pixelannahme und keine Hardwareaufnahme.

## Farben und Speicherstrategie

Zehn feste Bereiche: Uhrzeit, Datum, Sekundenleiste, Wetterbild/-text, Temperatur,
Luftfeuchtigkeit/%-Werte sowie Sensor 1–4. RGB mit je 0–255, einschließlich
Schwarz und Weiß; HTTP akzeptiert ausschließlich `#RRGGBB` oder exakt `auto`.
Der Standardmodus bewahrt bisherige Farben auch dort, wo mehrere Farben vorkommen:
Wetterbilder behalten ihre Pixelpalette, Sensorlabels und -werte ihre bisher
unterschiedlichen Farben. Eine eigene Wetterfarbe färbt die bestehenden
Wetterpixel einheitlich; Form, Position und Animation bleiben unverändert.
Bestehende normale und hochgeladene Animationen werden nicht eingefärbt.

Eigene Sensorfarbe hat Vorrang. Ohne Sensoroverride gelten Temperaturfarben für
Einheit `C`, `°C`, `F`, `°F`, die Feuchtefarbe für exakt `%`. Dies ist keine
automatische Erkennung der Messgröße: andere Prozentwerte erhalten bei Bedarf
eine eigene Sensorfarbe. Ohne passenden Override bleibt die alte Darstellung.
Globale Helligkeit, MQTT-Vorgabe, Nachtpriorität, vollständiges Nacht-AUS und
FastLED-Leistungsbegrenzung wirken danach unverändert auf den gesamten Frame.
Keine neue Heap-Allokation im Hauptloop.

`DisplayColors` belegt 32 Byte RAM. Persistenz außerhalb aller alten Layouts:

| Byte | Inhalt |
| --- | --- |
| 0–3 | Magic `CUCP` |
| 4 | Formatversion 1 |
| 5 | reserviert, muss 0 sein |
| 6–7 | Override-Maske für zehn Bereiche |
| 8–37 | zehn RGB-Tripel |
| 38–39 | reserviert, müssen 0 sein |
| 40–43 | FNV-Prüfsumme über Byte 0–39 |

Datei `/display-colors.bin`, temporär `/display-colors.pending`. Speichern:
temporär schreiben/flush/close → vollständig zurücklesen und prüfen → atomar
umbenennen → erst dann aktiven RAM-Zustand übernehmen. Keine Schreibzugriffe bei
unveränderten Farben. Bei Fehler bleibt die bestehende gültige Datei erhalten.
Fehler `FS-027` für unlesbare/ungültige Farbdatei; keine automatische Löschung,
Formatierung oder Überschreibung. Erst ausdrücklich bestätigtes Speichern kann
sie reparieren. Beim Fehlen der Datei gelten alte Standardfarben ohne
Migrationsschreibzugriff; uninitialisiertes LittleFS wird nicht formatiert.

GET/POST `/api/colors` verwenden vorhandene Anmeldung, Sitzung, CSRF-/Origin-
Prüfung und zentrales Fehlerverfahren. Unbekannte/doppelte Schlüssel, NUL im
Wert und ungültige RGB-Werte werden vor dem Schreiben abgewiesen. Teilmengen
der zehn Schlüssel sind möglich, ungenannte Bereiche bleiben erhalten.
Die GUI speichert die zehn Farben ausdrücklich gemeinsam; MQTT-Speichern ist
weiterhin eine getrennte Aktion und speichert keine Farben.

## Kompatibilität, Backups und Downgrade

- `DeviceCredentials` unverändert 88 Byte ab Offset 32; Settings, DisplayOptions,
  MQTT-Konfiguration, EEPROM-/NVS-Bereiche, Sicherheitsjournal, Partitionen und
  Firmware-/OTA-Marker unverändert. Kein neuer Eintrag in alten Speicherstrukturen.
- 2.0.11/Beta.1-Konfigurationen benötigen keine Layoutmigration. Fehlende
  Farbdatei führt nur zu RAM-Standardwerten; vorhandene Dateien/Animationen bleiben.
- Alte Firmware kennt die Farbdatei nicht und ignoriert sie. Rückkehr zu Beta.2
  liest sie wieder, soweit zwischenzeitlich kein ausdrücklich beauftragter
  Werksreset oder Formatieren erfolgte. Daraus keine Freigabe beliebiger
  Partitions-/Firmware-Downgrades ableiten; Beta 3 ist weiterhin ausstehend.
- **Backupformat 3 bleibt unverändert.** Alte Backups 1/2/3 werden weiterhin
  importiert. Export enthält die neuen Farben nicht; Import ändert diese nicht.
  Farben überstehen normale Neustarts und passende OTA-Updates, sind nach
  Werksreset/Formatieren aber ohne gesonderte Sicherung nicht wiederherstellbar.
  Diese Grenze wird in der GUI ausdrücklich angezeigt; kein stilles Format 4.

## Helligkeit und Sensor-GUI

Tag/Nacht erhalten je ein Zahlenfeld neben dem bisherigen Slider und weiterhin
die Prozentanzeige. Nur ganze Zahlen 1–100; leer, 0, 101, Brüche, Exponenten und
ungültige Zeichen blockieren Speichern. Der vorhandene serverseitige Parser
prüft unabhängig davon dieselben Grenzen. Kein Flash-Schreiben bei input/change.
Nacht-AUS/inaktiver Nachtmodus grauen beide Nachtregler aus und bewahren die
Werte. Statusabfragen überschreiben keine Entwürfe. Neuladen und Backupimport
synchronisieren beide Eingabeelemente und löschen überholte Gültigkeitsmeldungen.
MQTT unterstützt weiterhin seinen bisherigen Bereich 0–100/AUTO und Priorität.

Sensoren behalten IDs 0–3 in API und Speicherung sowie Anzeigenummern 1–4.
Alle vier DOM-Gruppen bleiben vorhanden; verborgen werden nur ungenutzte Felder.
Neue Konfiguration zeigt Slot 1. Nach plausiblem Topic folgt der nächste freie
Slot. Nur Label/Einheit oder ungültiges Topic öffnen keinen weiteren neuen Slot.
Bestehende ausgefüllte, deaktivierte und nicht zusammenhängende Slots bleiben
sichtbar. Bereits gespeicherte Label-/Einheitsdaten ohne Topic gelten als
deaktivierte Konfiguration. Die Farbzuordnung bleibt stets beim ursprünglichen Slot.

„Deaktivieren“ leert ausdrücklich nur das Topic, bewahrt Name/Einheit; zur
Reaktivierung Topic erneut eintragen. „Sensor entfernen“ leert alle drei MQTT-
Felder; Slot-Farbe bleibt gespeichert und kann separat auf Standard gestellt
werden. Beides zunächst nur Formularentwurf, wirksam erst mit „MQTT speichern“.
Kein zusätzlicher Enabled-Parameter, unverändert 24 Formularfelder, maximal vier
Sensoren sowie unveränderte Topics/Payloads. Bestehende Reconfigure-Logik trennt
und leert Telemetrie/Inboxes vor neuer Subscription; nicht neu implementiert.

## Tests und Ressourcen

Nach jedem Block vollständige Hostsuite und beide PlatformIO-Profile:

| Stand | Host-PASS | Wemos BIN / RAM | ESP32 OTA / RAM | ESP32 Reserve |
| --- | ---: | --- | --- | --- |
| Beta.1 Ausgang | 75 | 735248 / 51948 B | 1910016 / 66604 B | 56064 B / 53248 B sektorgenau |
| Datum | 76 | 735440 / 51948 B | 1910400 / 66604 B | 55680 B / 53248 B sektorgenau |
| Farben | 79 | 742928 / 52228 B | 1919184 / 66644 B | 46896 B / 45056 B sektorgenau |
| Zahlenfelder | 81 | 744496 / 52228 B | 1919568 / 66644 B | 46512 B / 45056 B sektorgenau |
| Dynamische Sensoren | 82 | 746544 / 52228 B | 1920256 / 66644 B | 45824 B / 45056 B sektorgenau |
| Final einschließlich kleiner GUI-Korrekturen | 82 | 746656 / 52228 B | 1920288 / 66644 B | 45792 B / 45056 B sektorgenau |

Limits unverändert Wemos 1044464 B, ESP32 1966080 B. Finale Wemos-Dateireserve
297808 B. Linker-Flash Wemos 742499 B, ESP32 1857783 B; statisches RAM-Limit
81920 bzw. 327680 B. Gegenüber Beta.1 Wemos +11408 B BIN/+280 B RAM,
ESP32 +10272 B BIN/+40 B RAM. Statisches RAM ist keine Messung freien Laufzeit-
Heaps oder maximaler Stacktiefe. Keine neue Bibliothek, keine Partitionserweiterung.
Elf freie ESP32-OTA-Sektoren bleiben für kontrollierte Beta.3-Entwicklung;
deren tatsächliche Größe muss erneut geprüft werden, keine pauschale Platzgarantie.

Neue Tests: vollständiger Datums-Scrollzyklus, RGB-Kanalgrenzen/Defaults/Präzedenz,
fehlende/defekte Farbdatei, atomare Speicherfehler, unveränderte Schreibvorgänge,
geschützte tatsächliche Farb-API, Farb-GUI, numerische GUI/Servergrenzen,
leere/teilweise/volle Sensorgruppen, Lücken und unveränderte 24-Feld-Anfragen.
Bestehende Tests für Nacht, MQTT-Helligkeit, Login/Logout, Backups, WLAN-Reconnect,
Wemos-Reset/ESP32-BOOT, Wetter/Animationen und OTA weiter aktiv.

Zwischenläufe: neue Fehlercode-Vertragszuordnung zunächst versehentlich vertauscht;
korrigiert, keine alten Codes geändert. Native RGB-Ausgabe wurde unter -Werror
als potentiell länger als sechs Hexziffern erkannt; explizit auf 24 Bit begrenzt,
keine Warnung abgeschaltet. In Firefox fiel auf, dass bestehende Button-CSS
`hidden` übersteuern konnte; gezielte gemeinsame CSS-Regel ergänzt. Tatsächlicher
Browser prüft Initialisierung, ausgeblendete Elemente und mobile Überlaufgrenze.
Framework-/FastLED-Warnungen bleiben von Projektwarnungen getrennt; keine neue
Projektwarnung im finalen Build. Keine Watchdogs oder Schutzmechanismen abgeschaltet.

[Desktop](previews/2.0.12-beta.2/gui-desktop.png) ·
[Smartphone](previews/2.0.12-beta.2/gui-mobile.png).
Echte Offline-Firefox-Screenshots der kompilierten/gzip-entpackten GUI, API und
Sitzungsdaten vollständig simuliert, keine Uhr angesprochen. Keine Hardwarefotos.

Private Nachweise im Entwicklungscheckout: `.pio/{tests,build}-beta2-*.log`,
`.pio/resources-beta2-*.json`, `.pio/gui-beta2-browser-validated.log` sowie
abschließende Paket-/Verifikationsdateien. Build-, Factory- und SHA-Angaben im
Testpaket ergänzen diesen Bericht.

## Manueller Hardwaretest – beide Plattformen, noch offen

1. Vorher JSON-Einstellungen und `.chaos`-Dateien sichern, aktuelle Version,
   WLAN/MQTT und eigene Animationen notieren. Keine absichtliche Formatierung.
2. Passende Beta.2-OTA manuell auf einem Testgerät installieren; Version in GUI
   und Diagnose prüfen. Factory nur bewusst zur USB-Neuinstallation ab 0x0;
   sie überschreibt alle vier MiB und ist niemals ein OTA-Image.
3. Upgrade von 2.0.11 oder Beta.1: sämtliche bisherigen Einstellungen, Zugangsdaten,
   Topics und Animationen müssen erhalten bleiben, Farben zunächst wie vorher.
4. Datumsanzeige kurz/lang und über vollständigen Lauf vergleichen; Vorzeichen,
   numerische Werte, IP-Startanzeige und normale Texte ebenfalls prüfen.
5. Je Bereich Farben einschließlich Schwarz/Weiß einstellen, Sensorfarbe gegen
   gemeinsame Temperatur/%-Farbe prüfen. Erst Speichern darf Darstellung ändern.
   Neustart und komplette Stromtrennung: alle gespeicherten Farben wiederherstellen.
6. Nachtmodus/MQTT-Helligkeit einschließlich 0/AUTO testen. Nacht-AUS muss alle
   Bereiche vollständig schwarz halten; Leistungsbegrenzung und Animationen prüfen.
7. Slider/Zahlenfelder für Tag/Nacht einschließlich 1/100 und ungültiger Eingaben
   testen. Ohne Speichern nach Neuladen weiterhin vorher gespeicherte Werte.
8. Sensoren nacheinander, mit Lücken und voll belegen, deaktivieren/entfernen,
   neu laden und neu starten; Slots, Topics, Labels und Farben nicht umnummeriert.
9. Alte Backups 1/2/3 importieren: alte Werte übernehmen, Farben unverändert.
   Vor Formatieren/Werksreset beachten, dass Backups Farben nicht enthalten.
10. WLAN kurz/lang abschalten und wiederherstellen; Offline-Start mit gespeicherten
    Daten, automatische MQTT-Wiederverbindung. Wemos dreimal RESET, ESP32 dreimal
    BOOT in zehn Sekunden; Einzel-/Doppeldruck und normale Neustarts dürfen kein
    Setup auslösen. Bestehende Hardwaregrenzen der Beta.1 beachten.
11. Login/Logout/30-Minuten-Ablauf, weiteres passendes OTA und mehrstündigen
    Heap-/Stack-/Brokerbetrieb testen. Keine Passwörter oder Rohspeicherdumps teilen.

Für erste kontrollierte Beta-Hardwaretests vorbereitet, keine Produktionsfreigabe.
ESP32-USB-Ersteinrichtung, Persistenz und physische OTA-Tests waren bereits zuvor
nicht vollständig bestätigt und werden durch Host-/Browser-/Imageprüfungen nicht ersetzt.

## Paket und Veröffentlichung

`dist/2.0.12-beta.2/ChaosUhr_2.0.12-beta.2_TEST.zip`, drei passende BINs,
SHA256SUMS, BUILD_INFO, Anleitung/Bericht, Roadmap, Vorschauen und bereinigte
Quellen/Lizenzen. Assets für ein gemeinsames Pre-Release in `release/`, ausschließlich
beide OTA-BINs und Preview-Manifeste in `preview/`. Nicht öffentlich aktiviert.
Prüfsummen und Quellcommit stehen in BUILD_INFO/SHA256SUMS; finale lokale
Commit-IDs im Abschlussbericht. Vorhandene Beta.1-Dateien niemals überschreiben.

[Deutsches Release-Changelog](RELEASE_v2.0.12-beta.2.md) ·
[Vorbereiteter Freigabeablauf](FREIGABEVORLAGE_2_0_12_BETA_2.md).

# ChaosUhr – Änderungen

## [2.1.0](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.1.0) – Stable für Wemos und ESP32

- Matrixgröße und Moduldrehungen für bis zu 512 LEDs. Die Uhrzeit wird dynamisch zentriert, der klassische 20×15-Aufbau bleibt unverändert.
- Neu gegliederte Weboberfläche mit mobiler Navigation, Hell- und Dunkelmodus, Farben für zehn Bereiche und Backupformat 4 mit Import der Formate 1 bis 3.
- Einrichtungscode per USB im Erstsetup, bewusster Setup-Aufruf bei vorhandenem WLAN und einmalige Sitzungsfortsetzung nach geplanten Neustarts.
- Wemos-spezifische Speichergrenze für MQTT-Pakete angepasst, damit Keepalive und Statusversand auch bei kleinerem zusammenhängendem Speicher funktionieren.

[Installationshinweise und Teststand](docs/RELEASE_v2.1.0.md)

## [2.1.0-beta.4](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.1.0-beta.4) – Pre-Release für ESP32

Die Wemos-Preview bleibt auf 2.1.0-beta.3.

- Uhrzeit über die gesamte Matrixbreite zentriert. Auf 32×16 bleiben bei 28 Pixel breiter Uhrzeit beidseitig zwei Spalten frei. Das Original mit 20 Spalten und 15 Zeilen bleibt unverändert.
- „Made by EntenPaule“ und GitHub-Link am unteren Rand der Weboberfläche.
- [Prüfbericht und Hardwaretests](docs/TEST_2_1_0_BETA_4.md)

## [2.1.0-beta.3](https://github.com/EntenPaule/ChaosUhr/releases/tag/v2.1.0-beta.3) – Pre-Release für Wemos und ESP32

- Matrixgröße, Module und individuelle Drehungen jetzt auch auf dem Wemos. 20×15 bleibt die Voreinstellung.
- Dieselbe Browseranmeldung kann geplante Neustarts für Matrix, LED-Pin und OTA überstehen.
- Kurze Rückmeldung zur fortgesetzten Anmeldung oder zur erneuten Passwortabfrage.
- Beide Boards zeigen den Code des aktiven Erstsetup-WLANs über USB. Eine spätere Abfrage im Setupfenster geht mit `CODE`.

## 2.1.0-beta.2 – ESP32-Moduldrehung

- Individuelle Bilddrehung 0°/90°/180°/270° je Modul mit nummerierter Vorschau.
- Geometrieformat 2 mit atomarem Speichern und schreibfreiem Import von Format 1.
- Alte Verdrahtung und 180°-Wechseldrehung erhalten; keine Partitionierungsänderung.
- Nur ESP32-Pre-Release und ESP32-Preview; Wemos/Stable unverändert, Hardwaretests ausstehend.

## 2.1.0-beta.1 – ESP32-Matrixgrößen

- Physische Matrixgröße bis 512 LEDs und Anordnung gleich großer Module wählbar.
- Nummerierte Verdrahtungsvorschau, Hoch-/Querformat und Vorlagen für 16×16-/32×8-Module.
- Bestehende 20×15-Inhalte werden flächenfüllend oder proportional ausgegeben.
- Atomare getrennte Konfiguration, geschütztes Speichern mit Neustart und automatischer Seitenneuladung.
- Nur klassischer ESP32-WROOM-32/4 MiB, Hardwaretests ausstehend. Wemos-Preview und Stable unverändert.

## 2.0.12-beta.3 – veröffentlichtes Pre-Release

- Backupformat 4 mit allen zehn RGB-Farben und Standardmodus; Formate 1–3
  importieren weiterhin, ohne Farben zu überschreiben.
- Sechs Einstellungsbereiche, feste Desktopnavigation, mobiles Hamburger-Menü,
  aufklappbare Boxen, Hell-/Dunkelmodus und erhaltene Eingaben beim Menüwechsel.
- Gemeinsame Updateoberfläche: gemessener Download-/Übertragungsfortschritt,
  begrenzte Neustartabfrage, erneute Anmeldung und bestätigte Versionsprüfung.
- Webressourcen auf beiden Plattformen komprimiert; keine Partitionierungsänderung.
- Versionslisten/automatische Downgrades entfallen; manuelle BIN-Installation und
  bestehende Stable-/Preview-Sicherheitsprüfungen bleiben erhalten.
- Nach ausdrücklicher Freigabe als Pre-Release/Preview veröffentlicht und öffentlich geprüft; Hardwaretests offen, Stable 2.0.11 unverändert.

- Datumslaufschrift mit einer freien LED vor den Punkten; passende Zeichenbreite und Scrollstrecke, unveränderte IP-/Textabstände.
- Individuelle RGB-Farben für Uhr, Datum, Sekundenleiste, Wetter, Temperatur, %-Werte und jeden der vier Sensoren. Standardmodus erhält bisherige Farben/mehrfarbige Wetterbilder; Animationen unverändert.
- Eigenständige 44-Byte-LittleFS-Farbdatei mit Version/Prüfsumme, geprüfter atomarer Speicherung und gezieltem FS-027; keine Layoutänderung an EEPROM, Credentials oder MQTT.
- Tag-/Nachthelligkeit mit synchronem Slider und Zahlenfeld (1–100), ohne Flash-Schreiben beim Eingeben; Nacht-/MQTT-Prioritäten unverändert.
- Dynamische Sensorfelder mit stabilen Slotnummern, Lücken, explizitem Topic-Leeren/Entfernen und separater Farbspeicherung.
- Korrekte CSS-Sichtbarkeit für hidden-Elemente und bereinigte Gültigkeitsanzeige beim Neuladen/Backupimport.
- 82 Host-PASS-Gruppen, beide Builds, echte native Matrixvorschauen und geprüfte Offline-Firefox-Ansichten. Physische Hardwaretests offen. Nach Nutzerfreigabe als Pre-Release und in beiden Preview-Kanälen veröffentlicht und öffentlich geprüft; Stable bleibt 2.0.11, keine Geräteaktion.
- Format-3-Backups bleiben kompatibel, enthalten keine neuen Farben und ändern diese beim Import nicht. Ältere Firmware ignoriert die Farbdatei; ein ausdrücklich ausgelöster Werksreset/Formatieren löscht sie.

[Entwicklungsbericht und Testplan](docs/ENTWICKLUNG_2_0_12_BETA_2.md).

# 2.0.12-beta.1 – veröffentlichtes Pre-Release

- Vorhandene WLAN-Zugangsdaten verhindern automatisches Setup auch bei langen Ausfällen und Offline-Start; asynchroner Reconnect und begrenzte Diagnose.
- Bewusstes WLAN-Setup ohne Datenlöschung: Wemos dreimal externer Reset in 10 s, klassischer ESP32 nach Nutzerfreigabe dreimal entprellter BOOT-Druck im laufenden Betrieb.
- RTC-only Wemos-Zähler außerhalb OTA-/Crashdaten; ESP32-Geste rein im RAM. Software-/OTA-/WDT-/Einschaltresets zählen nicht.
- Ein Pixel Abstand vor numerischem Dezimalpunkt; passende zentrale Breiten und Zentrierung, bisherige Datums-/Labelabstände erhalten.
- Prozentzeichen 5×5 mit klarer Diagonale; genaue Vorher-/Nachher-Matrixvorschauen aus nativem Rendercode.
- 75 Host-PASS-Gruppen und beide Builds erfolgreich. Echte Hardwaretests bleiben offen. Nach Nutzerfreigabe als Pre-Release veröffentlicht und beide Preview-Kanäle öffentlich geprüft; Stable bleibt 2.0.11, keine Geräteaktion.

[Deutsches Release-Changelog und Hardwaregrenzen](docs/RELEASE_v2.0.12-beta.1.md).

# 2.0.11 – Stable

- Vollständige LED-Nachtabschaltung und optionale MQTT-Helligkeit (0–100/AUTO); priorisierte Nachtabschaltung, keine Flash-Schreibzugriffe pro Nachricht.
- Übersichtliche Boxen für Anzeige, Helligkeit/Nachtmodus und Matrixverdrahtung; EEPROM-/LittleFS-Teilerfolge werden ehrlich gemeldet.
- Cookie-Sitzungen mit echtem Logout, 30 Minuten Inaktivität, CSRF und ungültigen Tokens nach Neustart.
- Zentrale Diagnose, kurze Aktionsmeldungen, stille initiale Sitzungsabfrage und gezielte sichtbare Bereinigung erwartbarer Sitzungsereignisse.
- Backupformat 3 mit Import von Format 1/2; keine Passwort-/Netzwerkdaten im Backup.
- MQTT-Stack-/Speicheroptimierungen, spezifische Feldfehler, leerer PUBLISH kein falscher MQTT-016 mehr.
- ESP32-Unterstützung mit komprimierter GUI, LittleFS-Diagnose und zeitlich begrenztem USB-Setup.
- Plattform-/Produkt-/Größen-/Integritätsprüfungen für OTA, unveränderte Partitionen und Credentials-/MQTT-Layouts.
- Finale Tests und beide Clean-Builds vor Veröffentlichung; ESP32-OTA, USB-Setup und Persistenz hardwareseitig noch nicht vollständig bestätigt. Siehe [Release Notes](docs/RELEASE_v2.0.11.md).

# 2.0.11-beta.5.3 – interne GUI-Aufteilung

- Eigene Box Helligkeit & Nachtmodus, gemeinsamer Speichern-Button mit ehrlicher EEPROM-/LittleFS-Koordination.
- Matrixverdrahtung als eigene Box mit eigenem Speichern unterhalb häufig verwendeter Einstellungen.
- Feldweise Speicherung verhindert unbeabsichtigtes Mitspeichern anderer Boxen.
- Wirksamer Status bleibt gerätebasiert, Entwürfe und Teilfehlerhinweise bleiben bei Statusabfragen erhalten.
- Keine Änderungen an Steuerlogik, APIs, Speicherlayouts oder Sicherheitsprüfungen.

# 2.0.11-beta.5.2 – interne Login-/Diagnosekorrektur

- Normale Sitzungsabfragen erzeugen keine neuen AUTH-001/020/021-Ereignisse.
- Nur markierte erwartbare Sitzungsereignisse nach Login aus der sichtbaren Diagnose ausblenden; intern erhalten.
- Kurze Rückmeldungen in Formularen, vollständige Details im Diagnosebereich.
- Begrenzte Browserdiagnose ohne Zugangsdaten oder Tokens; Schutzmechanismen erhalten.
- Keine Gerätezugriffe oder Veröffentlichung.

# 2.0.11-beta.5.1 – interne Empfangskorrektur

- Leere MQTT-PUBLISH-Nachrichten nicht länger als MQTT-016 verwerfen.
- Regression mit echtem espMqttClient-Parser und TCP-Fragmentierung.
- ioBroker-Rückweg getrennt dokumentiert; Hardwareursache weiterhin offen.
- Alte Beta.5-Artefakte unverändert, keine Veröffentlichung.

# 2.0.11-beta.4 – Entwicklung vorbereitet

## 2.0.11-beta.5 – intern

- Nachtabschaltung mit explizitem schwarzem Frame; GUI-Tag-/Nachthelligkeit bleibt erhalten.
- MQTT-Helligkeit als Opt-in: brightness/set, 0–100 und AUTO, retained und nichtblockierende GUI-Rückgabe.
- Separate atomare LittleFS-Richtlinie ohne EEPROM-/Credentials-/MQTT-Formatänderung.
- Backupformat 3; Import alter Formate 1 und 2 mit deaktivierten neuen Optionen.
- Gemeinsame Beta-Kennung beider Plattformen; keine Veröffentlichung/kein Hardwaretest.

Versionsnummer nach Veröffentlichung von Beta.3 weitergeführt. Noch keine zusätzlichen Funktionen, Firmware-Builds oder Release-Assets. Tag v2.0.11-beta.3 bleibt unverändert auf dem geprüften gemeinsamen Quellstand.

# 2.0.11-beta.3 – gemeinsamer Pre-Release ergänzt

Unveränderte hardwarebestätigte Wemos-BIN übernommen. ESP32-OTA und Factory aus gemeinsamem Quellstand gebaut; Hardware/AP/WLAN-Persistenz weiterhin offen. Auf ESP32 ausschließlich ungenutzten ESP8266-RTC-Diagnosecode ausgeschlossen, damit die echte BIN in den bestehenden OTA-Slot passt (1008 Byte Reserve). Keine Änderung der ESP8266-Firmware. [Release Notes](docs/RELEASE_v2.0.11-beta.3.md).

# 2.0.11-beta.3 (lokaler Wemos-Test)

Bestätigte Beta.2-Hardwaretests dokumentiert. GUI erklärt tatsächliche Automatikreihenfolge, Datenverfügbarkeit und Nachtmodus; lokale Auswahlvorschau ergänzt. Sekundenleistenhinweis präzisiert, da keine feste 5-%-Abschaltung existiert. Anzeige-/Wetter-/MQTT-/Sessionlogik unverändert. [Bericht](docs/BERICHT_2.0.11-beta.3.md). Keine Veröffentlichung.

# 2.0.11-beta.2 (lokaler Wemos-Test)

MQTT-Speicherpfad: Heap-Kandidat mit geprüftem Allokationsfehler, Referenz statt weiterer Stackkopie und kleine Rückleseblöcke. Stackframes nachgewiesen reduziert. Sichere RTC-Neustart-/Speicherschrittdiagnose und lokale Exception-Auswertung ergänzt. Reset auf Nutzerhardware noch zu klassifizieren; MQTT-007 separat offen. [Bericht](docs/BERICHT_2.0.11-beta.2.md). Keine Veröffentlichung.

# 2.0.11-beta.1 (lokale Diagnose-/Testversion)

MQTT: vollständige Browser-/Parser-Regression und sichere Feldkennung MQTT-022; gemeldete Hardwareursache weiterhin offen. Sitzungsverwaltung erhalten. Hinweis zur Sekundenleiste ergänzt. Nur Wemos-Testpaket, keine ESP32-Firmware und keine Veröffentlichung. Details: [Bericht](docs/BERICHT_2.0.11-beta.1.md).

# Änderungen

## 2.0.11 – lokale Entwicklung, nicht veröffentlicht

- Admin-Formularanmeldung, sichtbarer Anmeldestatus auf Haupt- und OTA-Seite, serverseitiger Logout und 30-Minuten-Inaktivitätsfrist. Zwei feste RAM-Sitzungen, getrennte zufällige Cookie-/CSRF-Werte, Cookie mit HttpOnly/SameSite=Strict; kein Basic-Fallback. GET-/Statusabfragen verlängern nicht; Logout/Ablauf/Neustart entwerten zugehörige Tokens. AUTH-020..024 ergänzt; jetzt 169 stabile Codes. [Sitzungen und API](docs/SITZUNGEN_2_0_11.md).
- MQTT-403 unabhängig von Login korrigiert: Origin-/Host-Prüfung berücksichtigt ASCII-Großschreibung und HTTP-Standardport, bleibt für fremde Hosts/Ports und fehlerhafte Origins geschlossen. Vorher-/Nachher-Regression und tatsächliche Cookie-/CSRF-/MQTT-Handler mit allen 24 GUI-Feldern auf beiden Plattformadaptern geprüft. Rohe Request-/Authentifizierungsdaten aus optionalen Projektserver-Debuglogs entfernt.

- Vollständiges lokales Testpaket mit eindeutig benannten OTA-Dateien für beide Controller und vollständigem 4-MiB-ESP32-Factory-Image für USB. Komponenten/Offsets aus tatsächlichen PlatformIO-Metadaten, binäre Partitionstabelle einschließlich MD5 geprüft, alle Komponenten und leeren Flash-Bereiche byteweise verifiziert. Flash-Anleitung, Checkliste, Einschränkungen, Prüfsummen, Quellcode und Lizenzen enthalten; keine Änderung der Updatekanäle.

- ESP32: Flash/NVS als WLAN-Speicher vor dem ersten Funkstart wählen; gespeicherte Konfiguration statt aktuell verbundener SSID prüfen. Routerausfall löscht keine Zugangsdaten, die 30-Sekunden-Frist und das geschützte Recovery-Portal bleiben erhalten.
- Einheitliche stabile Fehlercodes mit deutscher Beschreibung, technischer Ursache und Handlungsempfehlung für API, GUI und serielle Diagnose. Acht Einträge im RAM, ohne laufende Flash-Schreibzugriffe; Codevertrag und automatisch geprüfte Referenz.
- MQTT: keine leeren Fehlermeldungen bei HTTP 401, fehlgeschlagenen Antworten oder Sitzungsfehlern. Speicherfehler getrennt von DNS/TCP/Timeout, Brokerablehnung, Berechtigungen und Verbindungsabbruch melden; unbekannte Ursachen ausdrücklich allgemein lassen.
- MQTT-Dateispeicherung: einzelne LittleFS-Operationen unterscheiden und vorhandene Konfiguration bei Fehlern erhalten. Keine automatische Formatierung oder Löschung.
- Bereinigte, kopierbare Supportdiagnose über GUI und authentifiziertes `GET /api/diagnostics`, ohne Passwörter, Tokens, Topics oder Messwerte.
- Regressionstests für Coldstart-Modell, tatsächlichen MQTT-Controller mit simuliertem Transport, Dateifehler, 401-/GUI-Verhalten, Parser und Fehlercodes. Reale Hardwaretests stehen aus; keine Geräteinstallation oder Veröffentlichung.

[Entwicklungsbericht und Testergebnisse](docs/ENTWICKLUNGSBERICHT_2_0_11.md), [Fehlercodeliste](docs/FEHLERCODES.md).

## 2.0.10 – stabile Freigabe für Wemos und klassischen ESP32

- MQTT-Wetter und vier Sensorplätze für HA/ioBroker; wählbare Anzeigearten einschließlich nur Uhr/Wetter.
- LED-Datenpin über GUI mit gespeichertem Wert und bestätigtem Neustart.
- Sekundenleiste schaltbar, echte Kleinbuchstaben und Wochentag-Kurzform, eigene IP nach WLAN-Verbindung.
- ESP32 mit Uploads, Passwortmigration/Journal, abgesichertem OTA und eigenem Updatekanal.
- Einstellungssicherung Schema 2 mit Import alter Sicherungen, ohne Netzwerkzugänge oder LED-Pin.
- Separate Pakete mit passenden Quellen und getrennte GitHub-Updatekanäle; Installation nach Bestätigung in der GUI.

Neue Firmware noch nicht am Gerät getestet. [Releasebericht](docs/RELEASE_v2.0.10.md), [Upgrade](docs/UPGRADE_2_0_10.md), [MQTT](docs/MQTT_2_0_10.md).

## 2.0.8 – Wemos / ESP8266

- Härtung von HTTP-Parser, zentraler Anmeldung, CSRF für Einstellungen/OTA und WLAN-Portal.
- Gesalzener Passwort-Verifier mit erhaltender Migration, internem Journal und Tests aus Original-2.0.5-Daten.
- Kontrollierter OTA-Abschluss, Image-/CRC-/Produkt-/optionale SHA-256-Prüfung; keine rohen Dateisystem-Uploads.
- JSON-Einstellungssicherung mit Import-Vorschau und Zuordnung eigener Animationen über Dateifingerabdrücke.
- GUI für Online-Updates nach ausdrücklicher Bestätigung über einen statischen GitHub-Kanal; 2.0.8 wird als Vorabversion im Testkanal angeboten.
- Beim Gerätetest gefundene Origin-Restwerte im ESP8266-Stringpuffer bereinigt; Regressionstest bildet das tatsächliche `String::clear()`-Verhalten nach.
- Erweiterte Tests und Prüfung der Weitergabedateien. Nur Wemos; OTA von 2.0.7, Passwortmigration, Folge-OTA und sichtbare Anzeige auf einer Uhr bestätigt. [Testumfang](docs/RELEASE_v2.0.8.md).

HTTP bleibt lokal unverschlüsselt; Signaturpflicht ist nicht aktiviert. [Upgrade](docs/UPGRADE_2_0_8.md), [Sicherheit](docs/SICHERHEIT_2_0_8.md), [Updatekanal](docs/GITHUB_UPDATES.md).

## 2.0.7 – Wemos / ESP8266

- Gewünschte Animationen für die Automatik auswählen, einschließlich eigener Uploads.
- Zufällige Runden ohne Wiederholung oder Wiedergabe in Katalogreihenfolge; zwischen Animationen erscheint die Uhr.
- Bis zu acht eigene `.chaos`-Dateien in der Weboberfläche hochladen, herunterladen, deaktivieren und löschen.
- Strikt geprüftes Textformat für 20×15 Pixel, bis zu 16 Farben und 64 Bilder; Herz-Beispiel und ChatGPT-Vorlage enthalten.
- Übernahme alter Einstellungen bei unverändertem Admin-Speicher; gesonderter LittleFS-Speicher ohne automatische Formatierung.
- Erweiterte lokale Tests für Wiedergabe, Migration, Uploads, Speicherfehler und Weboberfläche.

Vorabversion: OTA-Start und Herz-Upload auf einem Wemos bestätigt; vollständiger Teststand in [docs/RELEASE_v2.0.7.md](docs/RELEASE_v2.0.7.md). Kein ESP32-Paket dieses Releases.

## Bisheriger Stand der Neufassung

- PlatformIO-Build, nicht blockierende Animationen, 30 Effekte mit Originalbildern.
- Deutsche Wochentage und Datum, NTP-Zeit mit deutscher Sommer-/Winterzeit.
- Weboberfläche für Helligkeit, Nachtmodus, Tempo und Matrixausrichtung.
- Admin-Ersteinrichtung ohne festes Passwort, geschütztes Web-OTA und bestätigter Werksreset einschließlich WLAN-Daten.
- Separate klassische ESP32-Portierung als 2.0.6 auf 2.0.5-Basis; deren Betrieb wurde später vom Nutzer bestätigt. Diese Rückmeldung gilt nicht für den neuen 2.0.10-Build.

MQTT-Datenempfang für ioBroker/Home Assistant ist seit 2.0.10 enthalten; MQTT-Fernsteuerung von Einstellungen ist nicht implementiert.

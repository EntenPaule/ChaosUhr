# ChaosUhr 2.0.12-beta.1 – lokaler Entwicklungsbericht

## Ausgang und Sicherung

Git-Ausgangspunkt `7c191dc08e2e8150c347f3540683d914a2403b71` vom lokalen
öffentlichen Hauptbranchstand; Firmware 2.0.11 Stable. Kein Remote-Fetch oder
Übernehmen fremder Änderungen, kein Gaming-Fork. Ursprünglicher Prozesscheckout
war sauber. Neuer Arbeitscheckout `.pio/dev-2.0.12`, Branch
`dev/2.0.12-beta.1`; lokaler Sicherungsbranch
`backup/before-2.0.12-beta.1-20261204` auf dem Ausgangscommit.
Die Root-Arbeitskopie hat kein gültiges eigenes Git-Repository.

Vor Änderungen: vorhandene vollständige Hostsuite (71 PASS-Gruppen) und beide
PlatformIO-Profile gebaut. Frische Ausgangs-Linker-/RAM-Werte stimmen mit den
archivierten Stable-Buildinformationen überein; die unveränderten archivierten
Stable-Dateien liefern die Vergleichs-BIN-Größen. Kein Hardwaretest daraus abgeleitet.

## 1. WLAN-Ausfall

Nachgewiesene Softwareursache: `serviceNetwork()` öffnete nach 30000 ms ohne
Verbindung unabhängig von `SavedWifiState::Available` ein WiFiManager-Portal.
`render()` zeigt bei aktivem Portal SETUP; die vorhandene 180-Sekunden-Portalfrist
passt zur Nutzerrückmeldung. Keine Behauptung eines aufgezeichneten ursprünglichen
AP-/Gerätemitschnitts.

Die eingerichtete Uhr bleibt nun im Stationsbetrieb und startet alle 30 Sekunden
asynchron einen Verbindungsversuch; SDK-Autoreconnect bleibt aktiv. Kein
waitForConnectResult, keine neue Warte-/Delay-Schleife. Zuvor bestätigte gespeicherte
oder verbundene WLAN-Konfiguration wird im RAM gemerkt. Ein späterer vorübergehend
leerer/unlesbarer SDK-Befund gilt nicht plötzlich als Ersteinrichtung.

Automatisches Portal nur bei eindeutig fehlenden WLAN-Daten ohne vorherigen
Konfigurationsnachweis. Ein unlesbarer Speicher wird nicht als leer geraten.
Ohne Admin-Ersteinrichtung bleibt der bestehende geschützte eigene Setup-AP aktiv.
Eine bekannte Station ohne erreichbaren AP startet auch nach langer Zeit kein
Portal. Bei Wiederverbindung starten bestehender HTTP-/mDNS-Dienst und MQTT
wieder; Zugangsdaten werden weder gelöscht noch durch Platzhalter ersetzt.

Eine Diagnose pro Ausfall statt wiederholtem Timeout-Log alle 30 Sekunden.
Nach erfolgreicher Verbindung wird diese Begrenzung zurückgesetzt. Öffentliche
AP-/Portal-/Ersteinrichtungspfade geprüft: PublicAccess::begin (Radiomodus),
startInitialPortal (ohne Admin), serviceNetwork (fehlende WLAN-Daten oder
explizite Tastengeste). Keine anderen autoConnect-/Portalstarts im Anwendungscode.

Die Uhr läuft bei Ausfall weiter, sofern eine Zeitbasis bereits vorhanden ist.
Nach vollständiger Stromtrennung ohne WLAN/NTP kann keine neue korrekte Uhrzeit
erraten werden; der vorhandene Zeitsynchronisationszustand bleibt maßgeblich.

## 2. Bewusstes Setup durch Tastengesten

**Freigegebene Abweichung vom ursprünglichen Auftrag:** Nutzerentscheidung
„ESP32: dreimal BOOT (empfohlen)“. Wemos bleibt dreimal Hardware-Reset.

### Wemos D1 mini / ESP8266

Drei als externe Resets gemeldete Neustarts innerhalb eines gesamten ca.
10-Sekunden-Fensters. Kein gleitendes neues Zehn-Sekunden-Fenster nach jedem Reset.
Counter und Starttakt liegen ausschließlich in 16 Byte User-RTC-RAM, Wortoffset 48
(Bytes 192–207). eboot 0–127, bestehende Diagnose 128–159 und Crashspur 160–191
bleiben unangetastet. Prüfsumme, Magic, Zählerbereich und kalibrierte RTC-Zeitbasis
werden geprüft. 32-Bit-Taktüberlauf innerhalb des kurzen Fensters ist abgedeckt.

Nur SDK-Resetgrund REASON_EXT_SYS_RST (6) ohne vorhandenen Crashbeleg zählt.
Power-on, Software-/OTA-Restart, Watchdog, Exception und Deep-Sleep verwerfen die
Folge. Nach Fensterablauf, bei gesperrtem Setup oder nach Auslösung wird der
RTC-Zähler gelöscht. Kein EEPROM-/NVS-/Flash-Zähler. Unsichere RTC-Lese-/Schreib-
oder Kalibrierungsergebnisse geben keinen Setup-Aufruf frei; SYS-008 nutzt die
vorhandene Fehlerdiagnose. Keine laufenden Flash-Logs.

Hardwaregrenze: Die Software vertraut der vom SDK gemeldeten Ursache und RTC-
Retention/-Taktbasis. Sehr kurze Versorgungseinbrüche, Reset-Beschaltung und ein
lange gehaltenes Reset-Signal sind physisch zu prüfen; keine Garantie aus einem
Hosttest über analoge Resetursachen oder Taktverhalten bei langem Hardwarehalt.
Bei unplausibler Zeitdifferenz beginnt höchstens eine neue erste Zählung.

Quellbasis für RTC-Skalierung und APIs: gepinnter
[ESP8266-Core 3.1.2 Esp.cpp](https://github.com/esp8266/Arduino/blob/3.1.2/cores/esp8266/Esp.cpp)
und dessen SDK user_interface.h; nicht aus einer angenommenen EEPROM-Belegung.

### Klassischer ESP32-WROOM

Drei BOOT-Drücke an GPIO0 im laufenden Betrieb, innerhalb von 10 Sekunden ab dem
ersten entprellten Druck. Je 35 ms stabiler Pegel; Loslassen zwischen den Drücken
ist erforderlich. Ein schon beim Start gehaltener Taster zählt nicht. Neustart,
Deaktivierung oder Timeout verwerfen die rein im RAM liegende Folge. Keine RTC-,
EEPROM-, NVS- oder Flash-Schreibvorgänge für diesen Zähler.

EN/CHIP_PU wird bewusst nicht gezählt: klassischer ESP32 meldet dafür keinen
zuverlässig vom Einschalten unterscheidbaren externen Reset. Der gepinnte
IDF-Header `esp_system.h` bezeichnet ESP_RST_EXT ausdrücklich als für ESP32 nicht
anwendbar. Offizielle Quellen:
[Reset-Ursachen](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/system/misc_system_api.html),
[CHIP_PU/Reset-Beschaltung](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32/schematic-checklist.html).
Ein Flash-Zähler für EN hätte Stromunterbrechungen nicht zuverlässig ausschließen
können. BOOT muss auf dem Board tatsächlich GPIO0 sein. Während Einschalten/Reset
den BOOT-Taster nicht gedrückt halten, sonst kann der ROM-Downloadmodus starten.
USB-DTR/RTS kann je nach Board dieselben Leitungen betätigen; Hostsimulationsdaten
sind keine Prüfung dieser elektrischen Beschaltung.

### Portalverhalten für beide Boards

Nur bei bestehendem gültigem Admin-Zugang, nicht während Werksreset/OTA-Neustart
oder gesperrten Zugangsdaten. Die Tastengeste setzt lediglich eine Setupanforderung;
WLAN-Service und bestehende AP-/CSRF-Schutzmechanismen bearbeiten diese. Ein
bewusst geöffnetes Portal bleibt auch bei verbundener Station offen, bis der
vorhandene Ablauf es schließt (Speichern/Beenden/Timeout). Kein zweiter Port-80-
Server parallel. Eine Geste während aktivem Portal wird nicht für später vorgemerkt.

SSID und geschütztes AP-Passwort stammen aus der bestehenden Einrichtung; der
Code wird weiterhin nur auf der Matrix angezeigt, nicht ins Log geschrieben.
WLAN-, MQTT-, Admin-Daten, Animationen und Einstellungen werden nicht gelöscht.
Nach Portalende wird der Stationsbetrieb mit den gespeicherten Daten fortgesetzt.

## 3. Dezimalpunkt

Bisherige Ursache: jedes Zeichen belegte drei Spalten plus eine Leerspalte; der
Punkt lag zusätzlich mittig in seiner Dreierspalte. Das erzeugte zwei freie LEDs
zwischen der letzten Ziffernspalte und dem Punkt. Numerische Wetter-/Temperatur-
und Sensorwerte verwenden jetzt einen Punkt mit einer Spalte und einem Pixel
Leerabstand links/rechts. Erkennung: numerisches Präfix, genau ein Dezimalpunkt,
danach Ziffern und optional eine Einheit. Datum/IP/Labels behalten ihre Abstände.

`textPixelWidth()` und `textPixels()` nutzen dieselben Metriken. Negative Zahlen,
Zentrierung und Scrollstrecke stimmen überein. Uhrzeit-Digitpositionen, Datumslauf-
text, normale Buchstaben und Nacht-/Helligkeitspriorität bleiben unverändert.
Kein zusätzlicher Heap und keine Render-/Konfigurationsobjekte späterer Betas.

## 4. Prozentzeichen

Neues 5×5-Zeichen mit durchgehender Diagonale und getrennten oberen/unteren
2×2-Bestandteilen. Ein Pixel Abstand zur vorhergehenden Ziffer. Breiten:
`0%`/`5%`: 9, `45%`: 13, `100%`: 17, `45.5%`: 19 Pixel. Alle geforderten Werte
passen ohne Scrollen vollständig in 20 Spalten. Längere Werte wie `-100%` werden
mit den tatsächlichen Zeichenbreiten gescrollt; es wird kein dauerhaftes Zeichen
weggekürzt. Sichtbereichsoptimierung verwirft keine sichtbaren Pixel.

[Vorher/Nachher PNG](previews/2.0.12-beta.1/matrix.png) ·
[SVG](previews/2.0.12-beta.1/matrix.svg) ·
[exakte Matrixdaten](previews/2.0.12-beta.1/matrix.json).
Erzeugt durch `scripts/preview_numeric_matrix.py` aus dem nativen alten Renderer
vom Ausgangscommit und dem aktuellen kompilierten Renderer. Farbe ist schematisch;
keine Aufnahme einer echten Matrix und keine Änderung der bisherigen Bereichsfarben.

## Automatisierte Tests

- Baseline 71 PASS-Gruppen; WLAN-Block 71; Dezimalblock 72; finaler Gestenblock 75;
  finaler Stand mit Prozentzeichen **75 PASS-Gruppen**.
- Nach jedem Block vollständige Hostsuite und beide PlatformIO-Profile SUCCESS.
- Echte serviceNetwork-Funktion in drei Adaptern: eine Stunde ohne Netz, kurze
  Ausfälle, Start ohne AP, transienter SDK-Befund, fehlende/unlesbare Daten,
  Wiederverbindung, explizites Setup online/offline, Portalende und millis-Wrap.
- Tatsächliche neue Boardadapter mit simulierten RTC-/GPIO-APIs: externe Resetfolge,
  Software/OTA/WDT/Power/Crash-Ausschluss, Read-/Write-Fehler, begrenzte RTC-Region,
  BOOT-Entprellung/Halten/Neustart. Zustandsautomaten zusätzlich unter Sanitizern.
- Native Pixeltests: Punktabstand, Breite, Zentrierung, Vorzeichen/Einheiten,
  Prozentdiagonale, alle Beispielwerte und sichtbare Pixel bei Scrollen.
- Bestehende MQTT-/HTTP-/Login-/Backup-/OTA-/Wetter-/Sensor-/Nacht-/Helligkeitstests
  bleiben aktiv. DeviceCredentials unverändert 88 Byte ab Offset 32.
- Erster Adapter-Zwischenlauf scheiterte an einer irreführend eingerückten
  Test-For-Schleife unter -Werror. Testformatierung korrigiert, keine Warnung
  abgeschaltet. Finale Suite bestanden.
- Keine neue projektbezogene Compilerwarnung; vorhandene Warnungen stammen aus
  den gepinnten Drittbibliotheken. Baseline enthält 18 Warnungstextklassen.

Private Logs im Entwicklungscheckout: `.pio/tests-2.0.11-baseline.log`,
`.pio/build-2.0.11-baseline.log`, `.pio/{tests,build}-beta12-{network,decimal,gesture-final,final}.log`.
Weitere Image-/Paketnachweise: `.pio/package-beta12-verification.log` und
`.pio/verification-beta12-final.json`.

## Ressourcen

| Ziel | OTA vorher | OTA Beta 1 | RAM vorher/nachher | Linker-Flash vorher/nachher | Freie OTA-Dateireserve |
| --- | ---: | ---: | --- | --- | ---: |
| Wemos | 733264 B | 735248 B | 51904 / 51948 B | 729115 / 731095 B | 309216 B |
| ESP32 | 1906480 B | 1910016 B | 66588 / 66604 B | 1844443 / 1847903 B | 56064 B |

Limits unverändert: Wemos 1044464 B, ESP32 1966080 B. ESP32 sektorgenau 53248 B
Reserve. Statisches RAM ist keine Messung freien Laufzeit-Heaps oder der
maximalen Stacktiefe. MQTT-Speicherpfad unverändert 96+272=368 B vor weiteren
Aufrufen. Wemos +44 B RAM/+1984 B BIN, ESP32 +16 B RAM/+3536 B BIN.
Frameworks und Bibliotheken unverändert gepinnt. Keine EEPROM-/Credentials-/MQTT-
oder Backupformatänderung, keine Partition-/OTA-/CI-Änderung und keine neue
Firmwarefunktion späterer Betas.

## Manuelle Hardwaretestanleitung

**Hier nicht ausgeführt.** Testdateien ausschließlich von dieser Beta 1 und für
das richtige Board verwenden; Details/Prüfsummen im lokalen Testpaket.

1. Vorher JSON-Einstellungen und eigene Animationen sichern. Keine Initialisierung,
   kein Werksreset und keine absichtliche Beschädigung produktiver Daten auslösen.
2. Nach beabsichtigtem OTA auf einem Testgerät Version 2.0.12-beta.1 bestätigen.
3. Bei eingerichteter Uhr AP kurz sowie länger als fünf Minuten abschalten:
   keine SETUP-Anzeige/AP-Aktivierung; bekannte Uhrzeit/Animation laufen weiter.
   AP wieder einschalten: WLAN und MQTT müssen ohne Reset wieder verbinden.
4. Testgerät bei nicht erreichbarem AP starten: kein automatisches Setup mit
   gültigen Daten. Ohne jemals gespeicherte Daten Ersteinrichtung separat prüfen.
5. Wemos: ein Reset, danach >10 s warten; zwei Resets und >10 s warten: kein Setup.
   Anschließend drei kurze RST-Drücke innerhalb insgesamt 10 s, etwa alle 1–2 s:
   Setup-Portal/Matrixcode. Explizit schließen oder Timeout abwarten; alte Daten
   und MQTT müssen anschließend weiterhin funktionieren.
6. ESP32: erst nach normalem Boot dreimal BOOT drücken/loslassen; je mindestens
   35 ms stabil, insgesamt <10 s. Ein/zwei Drücke, Prellen, Halten und >10-s-Lücke
   dürfen nicht auslösen. EN, Software-/OTA-Neustart und Kaltstart setzen die
   Folge zurück; kein Setup nur durch Neustarts. BOOT während Einschalten meiden.
7. Stromtrennung und normale Neustarts im vorgesehenen Testbetrieb prüfen,
   Zugangsdaten/Animationen danach unverändert. Wemos Resetgrund und SYS-008 bei
   Fehlern melden, keine Einrichtungscodes oder Rohspeicherdumps veröffentlichen.
8. Wetter-/Temperatur-/Sensorwerte `-5.2`, `23.5`, `0%`, `5%`, `45%`, `100%`,
   `45.5%` mit Vorschauen vergleichen; Datum, Label, Vorzeichen und Scrollen prüfen.
9. Nachtabschaltung, GUI-/MQTT-Helligkeit, Login/Logout und bestehendes OTA auf
   beiden Boards prüfen. Heap/Stack über längere Laufzeit beobachten.

**Empfehlung:** Für einen ersten kontrollierten Beta-Hardwaretest geeignet;
keine Produktions- oder Releasefreigabe aus Hosttests ableiten. Besonders die
Wemos-RTC-Retention/-Zeitbasis und reale BOOT-/Reset-Beschaltung sind offen.
Bekannte ältere ESP32-USB-/Persistenz-/OTA-Hardwaregrenzen bleiben separat offen.
Kein Gerät wurde durch diesen Auftrag angesprochen, geflasht, formatiert oder neu gestartet.

## Dateien und weitere Architektur

Testpaket unter `dist/2.0.12-beta.1/`, drei eindeutig bezeichnete BINs,
SHA256SUMS, Buildinformationen, diese Anleitung, Roadmap, Vorschauen und bereinigte
Quellen/Lizenzen. Factory nur für eine bewusst destruktive USB-Neuinstallation
ab 0x0, niemals OTA; sie überschreibt alle 4 MiB. Bestehende Geräte per passender
OTA aktualisieren. Kein öffentliches Manifest und kein Release-/Stable-Tag geändert.
Lokale Commits und exakte Prüfsummen stehen im Abschlussbericht/BUILD_INFO.

[Roadmap und Architektur für spätere Betas](ROADMAP_2_0_12.md).

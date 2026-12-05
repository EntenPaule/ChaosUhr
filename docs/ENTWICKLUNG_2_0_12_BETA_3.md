# ChaosUhr 2.0.12-beta.3 – lokaler Entwicklungsbericht

Historischer Vorbereitungsstand, inzwischen nach separater ausdrücklicher Freigabe
[veröffentlicht und öffentlich geprüft](VEROEFFENTLICHUNG_2_0_12_BETA_3.md).
Die folgende Dokumentation beschreibt die unveränderte freigegebene Vorbereitung.

Stand: 2026-12-05. Basis `1faead858a8e5f997a3ae696ad6798c4bba50706`,
Arbeitsbranch `dev/2.0.12-beta.3`. Keine Veröffentlichung, kein Tag/Push,
kein öffentlicher Manifestwechsel und kein Gerätezugriff.

## Umsetzung

### Backup und Restore

`src/main.cpp`: `exportSettings`, `validateBackupColors`,
`validateSettingsBackup`, `previewSettingsImport`, `applySettingsImport`.
Exportformat **4**, Importformate **1/2/3/4**. Alle zehn Schlüssel:
clock, date, seconds, weather, temperature, humidity, sensor0–sensor3.
Werte `auto` (Standardmodus) oder RGB-Hexwert `#rrggbb`.
Format 4 erfordert genau diese zehn gültigen Werte; unbekannte/falsche Felder
werden abgewiesen. Formate ohne Farben verändern weder gespeicherte Farben
noch vorhandene Farbentwürfe. Keine Migration oder Änderung der EEPROM-,
Credentials-, MQTT- oder 44-Byte-Farbdatei-Layouts.

Wie bisher: Vorschau → „Vorschau übernehmen“ → Einstellungen in ihren Boxen
explizit speichern. Farben über „Farben speichern“, Helligkeit/Nachtmodus über
deren Speichern-Schaltfläche und Anzeige über deren Speichern-Schaltfläche.
Kein vorgetäuschter atomarer Import über verschiedene Speicherbereiche.
Eigene Animationen bleiben separate `.chaos`-Dateien.

### Oberfläche

`src/main.cpp`: CSS, `setupGui`, `showSection`, `setNavigation`, `setTheme`.
Sechs Bereiche mit dauerhaft sichtbarer linker Navigation ab 900 CSS-Pixeln;
darunter ein Drei-Strich-Menü oben links. Auswahl/Escape/Hintergrund schließen
das Menü. Nur der ausgewählte Bereich ist sichtbar. Bestehende DOM-Knoten werden
verschoben, nicht bei jedem Wechsel neu erzeugt oder geladen. Entwürfe und
Ereignisbehandlung bleiben erhalten. Boxen und längere Erläuterungen sind
aufklappbar. Nur die Theme-Auswahl wird in localStorage gespeichert.

Wetterfelder liegen in einer eigenen Box. Deren bestehender MQTT-Endpunkt
bekommt nur weatherTopic/temperatureTopic/staleSeconds (3 Felder);
MQTT-Speichern bekommt die anderen 21 Felder. Beide nutzen denselben unveränderten
Backend-Parser und unveränderte Konfiguration. Kein MQTT-Payload-/Topic- oder
Empfangslogik-Umbau. Beim Aktualisieren von MQTT bleiben Wetterentwürfe erhalten.
Netzwerk zeigt den Status und erklärt die bestehenden Setup-Gesten.

### Integriertes Update

`include/ota_ui.h` enthält nun nur das gemeinsame lokale OTA-JavaScript.
GET `/update` und `/` liefern dieselbe HTML-/Login-/Diagnoseoberfläche;
POST und Multipart-OTA-Controller bleiben unverändert geschützt.
`/ota.js` liefert das Modul, ohne externen Code. Stable-/Preview-Suche,
SemVer-Vergleich, Zustimmung, Plattform-/Pin-/Flash-/Größenprüfung und
SHA-Weitergabe bleiben erhalten. Keine Versionsliste, keine zusätzlichen
Manifeste, kein automatisches Downgrade. Manuelle BIN-Installation bleibt.

Download: tatsächlich gelesene Streambytes; Übertragung: tatsächlich gemessene
XMLHttpRequest-Uploadbytes einschließlich Multipart-Dateikopf. Bei unbekannter
Länge unbestimmte Anzeige. Keine Prozentwerte für Flashschreiben, Prüfphase oder
Neustart. Die Firmware validiert das tatsächliche Image weiterhin serverseitig.

`/api/status` enthält ergänzend eine unabhängige öffentliche 64-Bit-Bootkennung
und Laufzeit. Dies ist kein Authentifizierungstoken. Nach Upload folgt nur
GET-Polling, höchstens 120 Sekunden; normale Hintergrundabfragen pausieren während
der kontrollierten Neustartsuche. Serverseitige Authentifizierung/CSRF/Idlefrist
bleiben unverändert. Nach Neustart ist erneute Anmeldung erforderlich.
Die Abfrage löscht dabei keine laufende Passworteingabe bei jedem Poll.
Erfolg erfordert eine neue Bootkennung und bei Kanalupdates exakt die erwartete
Version. Danach echte Navigation nach `/`, damit auch das neue GUI geladen wird;
die Übersicht erscheint automatisch. Manuelle Installation derselben Version
wird durch neue Bootkennung unterscheidbar.

Nur öffentliche Version/Bootkennung/Zeitmarken liegen vorübergehend in
sessionStorage; keine Passwörter, Cookies oder CSRF-Tokens. Bei Timeout oder
abweichender Version kurze Rückmeldung, Details zentral in Diagnose
(OTA-022/023/024), nur GET-Retry, keine automatische erneute Installation.
Ein Link öffnet bei inkompatibler alter Zielfirmware deren eigene Übersicht.
Die erste Installation von Beta.3 aus alter Firmware nutzt noch deren alten
Updater; der neue Ablauf kann vorher nicht wirksam sein. Ohne TLS bleiben
lokale HTTP-Grenzen bestehen; nur vertrauenswürdiges Netz verwenden.

### Speicher und unveränderte Logik

`scripts/compress_esp32_web.py`: tatsächliche C++-Initialisierer deterministisch
als gzip, nun für beide Public-Boards und zusätzlich die bestehende Setupseite.
Kein Laufzeit-Kompressor, keine zusätzlichen Firmwarebibliotheken/Frameworks.
Browser dekomprimiert. Identische gzip-Bytes werden in beiden echten BINs geprüft.

| Plattform | Beta.2 | Beta.3 | Veränderung |
| --- | ---: | ---: | ---: |
| Wemos OTA-BIN | 746656 B | 672880 B | −73776 B |
| Wemos OTA-Reserve (Limit 1044464 B) | 297808 B | 371584 B | +73776 B |
| Wemos statisches RAM / 81920 B | 52228 B | 52308 B | +80 B |
| ESP32 OTA-BIN | 1920288 B | 1926720 B | +6432 B |
| ESP32 OTA-Reserve (Slot 1966080 B) | 45792 B | 39360 B | −6432 B |
| ESP32 sektorgenaue Reserve | 45056 B | 36864 B | −8192 B |
| ESP32 statisches RAM / 327680 B | 66644 B | 66660 B | +16 B |

Linker-Flash: Wemos 668735 B, ESP32 1864067 B. Freies statisches RAM:
Wemos 29612 B, ESP32 261020 B. Laufzeit-Heap, Stack und Lastverhalten bleiben
Hardwareprüfungen. Kein RAM-Erfolg aus statischen Linkerwerten ableiten.
ESP32 gewinnt gegenüber seinem bereits komprimierten Beta.2-UI keinen
Gesamtplatz: neue Funktion/Diagnose kostet netto 6432 B. Die verbleibende
OTA-Reserve ist knapp und wird ausdrücklich nicht als unbegrenzt bezeichnet.
Keine Partitionierungsänderung und keine Funktionsentfernung zur Platzersparnis.

Bestehende Nacht-, Helligkeitsprioritäts-, Wetter-, Sensor-, Matrix-,
Animations-, MQTT-Empfangs-, Speicherlayout- und OTA-Validatorlogik unverändert.
`src/public_access.cpp` ändert nur die Auslieferung der vorhandenen Setupseite
auf gzip; ihre Zugriffskontrolle/Provisionierung bleibt bestehen.

## Prüfung und Testpaket

- Vollständige Hostsuite mit beiden Plattformadaptern: **84 PASS-Gruppen**,
  native relevante Parser/Controller mit ASan/UBSan.
- Beide PlatformIO-Umgebungen vollständig clean gebaut; danach finale
  GUI-Ressourcen erneut kompiliert. Beide Builds erfolgreich.
- `test_backup_ui.js`: Export/Restore aller Farbwerte und Standardmodus,
  alte Formate 1–3 erhalten alle zehn Entwürfe, strikte Schema-/Größenprüfung,
  keine impliziten Schreibzugriffe/Geheimnisse.
- `test_gui_navigation.js`, bestehende Settings-/Helligkeits-/MQTT-/Sessiontests:
  Navigation, unveränderte Entwürfe, getrennte Speicherzuständigkeiten und Zugriffsschutz.
- `test_update_flow.js`: echte Stream-/XHR-Codepfade, Überlauf/Kürzung,
  gemessene Bytes, gleicher/neuer Boot, Login, nicht gelöschter Loginentwurf,
  Versionsabweichung, Timeout/GET-Retry, genau ein Upload, keine Tokenpersistenz.
- Echte Firefox-Prüfung mit gzip-Ressourcen und **ausschließlich Loopback-Mockuhr**:
  vier Desktop-/Smartphone-Prüfungen in Hell/Dunkel; natürliche DOM-Gruppierung,
  eindeutige IDs, Hamburger, Entwürfe, lokale Ressourcen und kein horizontaler
  Überlauf. Online-/manueller OTA-Ablauf mit nativem fetch-Stream und XHR,
  simulierter Nichterreichbarkeit, ungültiger Sitzung, Anmeldung, Versionsprüfung
  und echter automatischer Navigation zur neuen Übersicht.
- Echte Firmwarevalidatoren: richtige BIN akzeptiert; Mutation, Kürzung,
  falscher Chip, falsche SHA und Factory als OTA abgewiesen.
- ESP32-Factory: Komponenten aus tatsächlichen PlatformIO-Metadaten,
  Partitionen CSV/bin/MD5, Slots, Image-Metadaten und FF-Bereiche geprüft.
  Bootloader 0x1000, Partitionen 0x8000, boot_app0 0xe000, Anwendung 0x10000.
  4-MiB-Factory ab **0x0**, ausschließlich destruktive USB-Neuinstallation.
- Quell-/BIN-/Paketprüfung auf bekannte lokale Geheimnisse und Tokenmuster;
  keine privaten Dateien in Quellenpaket oder Commits.
- ZIP-CRC/entpackte Bytegleichheit/interne und externe Prüfsummen; bestehende
  verteilte Artefakte nicht überschrieben. Lokal vorbereitete Preview-Dateien
  verwenden ausschließlich die richtigen OTA-BINs, niemals Factory.

Testpaket: `dist/2.0.12-beta.3/ChaosUhr_2.0.12-beta.3_TEST.zip`.
Darin Firmware, Quellen, Anleitung, Release Notes, vier Screenshots, Roadmap,
Buildinformationen und Prüfsummen. `release/` enthält vier freigabepflichtige
Assets; `preview/` die beiden OTA-BINs und ausschließlich die zwei bestehenden
Preview-Manifeste. Größen/SHA/Quellcommit stehen in BUILD_INFO und SHA256SUMS.
Keiner dieser lokalen Vorbereitungsdateien ist eine Veröffentlichungsfreigabe.

## Screenshots

- [Desktop dunkel](previews/2.0.12-beta.3/gui-desktop-dark.png)
- [Desktop hell](previews/2.0.12-beta.3/gui-desktop-light.png)
- [Smartphone dunkel](previews/2.0.12-beta.3/gui-mobile-dark.png)
- [Smartphone hell](previews/2.0.12-beta.3/gui-mobile-light.png)

## Erforderliche Hardwaretests auf beiden Boards

1. Passende OTA-BIN manuell installieren; Version/Gerätetyp prüfen.
2. Navigation, Theme, alle Speichern-Boxen und Wiederanmeldung testen;
   Entwürfe beim Menüwechsel erhalten, tatsächliche Zustände erst nach Speichern.
3. Zehn unterschiedliche Farben plus Standardmodus exportieren, verändern,
   importieren, explizit speichern und nach Stromtrennung prüfen. Altes Format 3
   importieren: vorhandene Farben bleiben erhalten.
4. Tag/Nacht-AUS, MQTT-Helligkeit/AUTO, Automatik, Wetter, vier Sensoren,
   Animationen sowie LittleFS/WLAN/MQTT nach Neustart unverändert prüfen.
5. OTA mit neuer Bootkennung/Version, Sitzung nach Reboot, automatische Übersicht;
   beide realen ESP32-Slots, langsames Netz, Verbindungsabbruch und Strombedingungen
   kontrolliert prüfen. Keine Watchdogs oder Schutzmechanismen deaktivieren.
6. ESP32 USB-Setup ohne Matrix, fünf Minuten Schutz, ACK, AP-Anmeldung,
   WLAN-Persistenz nach vollständiger Stromtrennung und Reconnect separat bestätigen.
7. Langzeit-Heap/Stack, parallele Browser-Tabs und komprimierte GUI im echten Netz.

Bisherige Hardware-Rückmeldungen zu älteren Versionen bleiben gültige historische
Befunde; sie bestätigen nicht die neue Beta.3. Kein Hardwaretest wird hier behauptet.

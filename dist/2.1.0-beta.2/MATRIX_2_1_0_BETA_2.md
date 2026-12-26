# ChaosUhr 2.1.0-beta.2 – einzelne ESP32-Module drehen

Lokaler Teststand für ESP32-WROOM-32 mit 4 MiB Flash und bis zu 512 WS2812B/GRB-LEDs.
Keine Veröffentlichung, keine Gerätezugriffe. Wemos wurde nicht gebaut.

## Zwei gegeneinander um 90° gedrehte 16×16-Module

1. Unter **System → Matrixgröße & Module (ESP32)** die passende Vorlage wählen:
   **32 breit × 16 hoch** für nebeneinander oder **16 breit × 32 hoch** für übereinander.
2. Tatsächlichen Anfang und Reihenfolge der Datenkette einstellen. Die Pixelverdrahtung
   innerhalb der Module weiterhin unter **Matrixverdrahtung** separat speichern.
3. Unter **Modul in der Datenkette** Modul 1 oder 2 auswählen. Modul 1 enthält
   LED 0–255, Modul 2 LED 256–511. Die Nummer bezeichnet die Datenkette,
   nicht immer links/rechts oder oben/unten.
4. **Zusätzliche Bilddrehung** unabhängig je Modul auf 0°, 90°, 180° oder 270° setzen.
   Die Winkel beschreiben eine Drehung des dargestellten Bildes im Uhrzeigersinn,
   von vorne auf die Matrix gesehen. Bei umgekehrt eingebautem Modul kann also
   eine Korrektur von 270° statt 90° nötig sein.
5. Die nummerierte Vorschau prüfen: Grün ist die erste, Rot die letzte LED.
   Die ältere Option „Jedes zweite Modul um 180° gedreht“ bleibt erhalten;
   ihre Drehung wird zur individuellen Drehung addiert. Für den einfachen
   Fall beide Module zunächst ohne diese Zusatzoption einstellen.
6. **Matrixgröße & Module speichern** bestätigen. Änderungen werden gemeinsam
   atomar gespeichert und erst nach dem angekündigten Neustart aktiv.
   Gegebenenfalls erneut anmelden. Eine unveränderte Konfiguration löst keinen Neustart aus.

Alle bisher gültigen Modulgrößen bleiben zulässig, auch rechteckige Module.
Bei 90°/270° vertauscht die lokale LED-Zuordnung die Achsen innerhalb des Moduls.
Die bestehende logische 20×15-Zeichenfläche und Animationen werden weiter skaliert.
Kein HUB75, kein RGBW und kein neues Animationsformat.

## Speicherung und Kompatibilität

- Nur `/matrix-geometry.bin` erhält Format 2 (148 Byte statt 20 Byte). Zwei Bits
  je Modul erlauben individuelle Drehungen für sämtliche bis zu 512 Module.
- Alte Format-1-Dateien werden unverändert gelesen; vorhandene 180°-Wechseldrehung
  bleibt erhalten. Kein Schreiben beim Start oder bei unverändertem Speichern.
- Explizites Speichern einer Änderung schreibt Tempdatei, Prüfsummen-/Readback-Prüfung
  und atomare Umbenennung. Fehler erhalten die bisherige Datei.
- EEPROM, Zugangsdaten, MQTT, Backupformat 4 und Partitionen bleiben unverändert.
  Matrixhardware ist weiterhin nicht Teil des Einstellungsbackups.
- Manuelles Zurückgehen auf Beta.1: Diese kennt Format 2 nicht und verwendet
  bei FS-028 die Standardgeometrie 20×15. Ein Downgrade der Matrixkonfiguration
  ist nicht implementiert. Andere Einstellungen werden dadurch nicht gelöscht.
- Kein automatisches Formatieren. Bei fabrikneuem Speicher zuerst bewusst
  „Datenspeicher einrichten“ unter Anzeige → Eigene Animationen / Speicher verwenden.
  Ohne passende Matrix kann die bestehende USB-Einrichtung helfen.

## Testanleitung auf echter Hardware – noch ausstehend

- OTA statt Factory für vorhandene Uhr verwenden; Einstellungen vorher sichern.
- Beide 16×16-Module bei 0°/90°, 0°/270° und unterschiedlichen Kombinationen
  prüfen; Datenkette, Start-Ecke und Zickzack mit Vorschau abgleichen.
- Uhrzeit, Sekundenleiste, Animationen, Wetter, Nachtmodus und MQTT-Helligkeit prüfen.
- Speichern, automatische Rückkehr/Anmeldung und 30 Sekunden Stromtrennung:
  Modulwinkel, WLAN, MQTT und Animationen müssen erhalten bleiben.
- Beide OTA-Slots, Laufzeitheap und Versorgung der 512 LEDs prüfen.
  Softwarestrombegrenzung ersetzt keine passende Stromversorgung/Verdrahtung.
- Factory-Datei nur zur bewusst gewählten USB-Neuinstallation ab **0x0**;
  sie überschreibt gespeicherte Flash-Daten. **Niemals als OTA verwenden.**

Automatisierte Hosttests und Firefox-Prüfungen benutzen lokale Fixtures,
keine angeschlossene Uhr. Größen, Prüfsummen und tatsächliche Testergebnisse
stehen in `BUILD_INFO_2.1.0-beta.2.json` und `SHA256SUMS.txt` im Testpaket.

# Anzeige, Animationen und Sicherung

Ab 2.1.0 erreichst du die Einstellungen über **Anzeige**, **MQTT**, **Wetter**, **Netzwerk** und **System**.

## Anzeige und Automatik

Wähle **Nur Uhrzeit**, **Gewählte Animation** oder **Automatik**. In der Automatik kannst du Uhrzeit, Animationen, Wetter und Sensorwerte kombinieren. Sind Uhrzeit und Animationen aktiv, wechselt die Uhr zwischen beiden. Für Uhrzeit und Wetter ohne Animationen lass nur diese beiden Kategorien aktiv. Bei fehlenden aktuellen Daten wird die betroffene Datenszene übersprungen.

Bei **zufälliger** Wiedergabe kommt jede gewählte Animation einmal pro Runde. **Der Reihe nach** spielt sie in Katalogreihenfolge. Die Szenendauer lässt sich von 5 bis 120 Sekunden einstellen. [Details zur Animationsauswahl](../AUTOMATIK_2_0_7.md).

## Helligkeit und Nachtmodus

Stelle Tag- und Nachthelligkeit getrennt ein. Das Nachtfenster kann über Mitternacht reichen. Ab 2.0.11 kannst du in diesem Zeitraum die LEDs vollständig abschalten. WLAN und MQTT laufen weiter. Für die optionale Fernsteuerung siehe [MQTT-Helligkeit](mqtt.md#helligkeit-steuern).

## Eigene Animationen

Lade eine `.chaos`-Datei im Webinterface hoch und wähle sie anschließend als Einzelanimation oder für die Automatik aus. Es gibt acht Upload-Plätze und ein Limit von 24 KiB je Datei. Auf dem ESP32 passen wegen des kleineren Dateisystems nicht acht maximal große Dateien gleichzeitig. Verwende [Herz.chaos](../../examples/Herz.chaos) als Beispiel. [Dateiformat](../ANIMATIONEN_FORMAT.md) · [Vorlage für eigene Motive](../CHATGPT_ANIMATION_PROMPT.txt)

**Speicher initialisieren** löscht die Dateien in diesem Speicher. Sichere vorhandene Animationen vor diesem Schritt.

## Einstellungen sichern und wiederherstellen

Exportiere die Einstellungen als JSON. Eigene Animationen separat herunterladen. WLAN-, Admin- und Broker-Zugangsdaten sowie den LED-Pin bei Bedarf separat notieren; sie sind nicht Teil der Sicherung.

Beim Import zuerst die Vorschau prüfen und übernehmen. Das füllt nur die Formulare. Erst die Speichern-Schaltflächen der jeweiligen Bereiche ändern die Uhr. Stable 2.1.0 exportiert Format 4 mit RGB-Farben. Beim Import älterer Backups der Formate 1 bis 3 bleiben die bisherigen Farben erhalten. Sichere die Matrixmaße und Drehungen separat. Das Zuordnen eigener Animationen setzt voraus, dass die Dateien bereits auf der Zieluhr hochgeladen wurden.

**Werksreset:** Ein bestätigter Werksreset löscht Uhreinstellungen, Admin-Zugang, WLAN und eigene Animationen. Danach beginnt die [Ersteinrichtung](wlan-und-ersteinrichtung.md) erneut.

[Zur Übersicht](README.md)

# MQTT, Wetter und Sensoren

Die Uhr holt Wetterdaten nicht selbst aus dem Internet. ioBroker, Home Assistant oder ein anderer Publisher liefert sie über deinen MQTT-Broker. MQTT ist ab Werk aus und nutzt lokales TCP ohne TLS.

## Verbindung einrichten

1. Im Webinterface anmelden. In der Preview findest du die Verbindung unter **MQTT**, in Stable unter **MQTT, Wetter und Sensoren**.
2. MQTT einschalten. Broker, Port und gegebenenfalls Benutzer und Passwort eintragen. Das Passwortfeld bleibt beim erneuten Öffnen leer; beim Speichern behält ein leeres Feld das bisherige Passwort. Die Löschoption entfernt es ausdrücklich.
3. Konkrete Topics für Wetter und die gewünschten Sensorplätze eintragen und speichern. In der **Automatik** anschließend Wetter und/oder Sensorwerte aktivieren und die Anzeige-Einstellungen speichern.

## Was die Uhr empfängt

| Funktion | Beispieltopic | Beispielinhalt |
| --- | --- | --- |
| Wetter | `haus/wetter` | `{"condition":"partlycloudy","temperature":17.2}` |
| Separate Außentemperatur | `haus/aussentemperatur` | `17.2` in °C |
| Einer von vier Sensoren | `haus/wohnzimmer/temperatur` | `21.4` oder `{"value":21.4}` |

Für ioBroker: Lass deinen MQTT-Adapter den gewünschten Datenpunkt auf den Beispieltopic veröffentlichen, ersetze den Topic bei Bedarf durch deinen eigenen und trage auf der Uhr **denselben** Topic, Anzeigenamen und die Einheit ein. In Home Assistant geht das beispielsweise mit der Aktion `mqtt.publish`.

Aktuelle Werte erscheinen nur in aktivierten Szenen. Fehlt ein Wert oder ist er älter als die in der Uhr konfigurierte Zeitgrenze, überspringt die Automatik die Szene. Die Uhr misst das Alter ab Empfang. Retained-Werte können direkt nach Verbindungsaufbau angezeigt werden, obwohl sie an der Quelle älter sind. [Alle Wetterzustände, Datenformate und Grenzen](../MQTT_2_0_10.md).

## Was die Uhr sendet

Bei aktivierter Discovery veröffentlicht die Uhr Firmwareversion und WLAN-Signal als Diagnose-Entitäten. Die Topic-Basis ist standardmäßig `chaosuhr/<gerätekennung>` und lässt sich konfigurieren. Darunter liegen `/state` für den Diagnosestatus und `/availability` für `online` bzw. `offline`, einschließlich Last Will. Die Uhr sendet ihre Broker-Zugangsdaten nicht in Diagnose oder Einstellungssicherung.

## Helligkeit steuern

Ab **2.0.11** kannst du unter **Helligkeit & Nachtmodus** die MQTT-Helligkeitssteuerung ausdrücklich einschalten. Die Oberfläche zeigt das zugehörige Befehlstopic: `<Basis>/brightness/set`. Sende als Text eine ganze Zahl von `0` bis `100` oder exakt `AUTO`, um zur lokalen Automatik zurückzukehren. Retained-Werte werden angenommen. Wenn die vollständige Nachtabschaltung aktiv ist, hat sie Vorrang. Andere Einstellungen wie WLAN oder LED-Pin lassen sich darüber nicht ändern.

[Zur Übersicht](README.md)

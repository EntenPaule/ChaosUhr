# WLAN und Ersteinrichtung

Diese Schritte sind für eine neue Uhr oder eine bewusst zurückgesetzte Installation. Nach einem normalen OTA-Update bleiben bei passendem Layout die gespeicherten Zugangsdaten erhalten.

1. Starte die Uhr. Die Matrix zeigt **SETUP** und bei der Admin-Ersteinrichtung einen zwölfstelligen Zahlencode.
2. Verbinde dein Handy oder deinen Rechner mit **ChaosUhr-Setup-XXXXXX**. Das Passwort für dieses Setup-WLAN ist der angezeigte Code. Bleib verbunden, auch wenn das Gerät „kein Internet“ meldet.
3. Öffne im Browser **http://192.168.4.1/**. Setze ein eigenes Admin-Passwort mit 16 bis 64 druckbaren ASCII-Zeichen und wiederhole es. Leer- und Sonderzeichen sind möglich, Umlaute nicht.
4. Nach dem Speichern startet die Uhr neu. Wenn sie noch keine passenden Heim-WLAN-Daten hat, verbinde dich erneut mit dem Setup-WLAN, öffne das Portal und hinterlege dort dein Heim-WLAN. Nutze ein 2,4-GHz-Netz.
5. Sobald die Uhr verbunden ist, zeigt sie ihre IP-Adresse als Lauftext. Wechsel mit Handy oder Rechner zurück ins Heimnetz und öffne diese IP im Browser. Alternativ versuche **http://chaosuhr.local/**. Melde dich im Formular mit deinem selbst gesetzten Admin-Passwort an.

Der Zahlencode fürs Setup-WLAN und das Admin-Passwort sind zwei verschiedene Dinge. Benutze die Oberfläche im vertrauenswürdigen lokalen Netz; gib sie nicht direkt ins Internet frei.

## Ohne angeschlossene Matrix ab 2.1.0-beta.3

Öffne den seriellen Monitor mit **115200 Baud**. Beim Start des Erstsetup-WLANs
zeigt die Uhr dessen Namen und zwölfstelligen Code. Innerhalb der ersten fünf
Minuten kannst du vor der Admin-Einrichtung auch `CODE` mit Zeilenende LF senden.
Halte Konsolenmitschnitte privat. [Testanleitung](../TEST_2_1_0_BETA_3.md)

## Wenn es hakt

- **Nach dem Admin-Passwort steht wieder SETUP:** Ein Neustart an dieser Stelle kann normal sein. Prüfe, ob das Setup-WLAN wieder erscheint und ob sich das Portal für den nächsten Schritt öffnen lässt. Die Anzeige allein beweist keine Neustartschleife.
- **Das Portal geht nicht auf:** Prüfe, ob dein Gerät noch mit dem Setup-WLAN verbunden ist. Gib die vollständige HTTP-Adresse direkt ein, statt über die Suche zu gehen.
- **Die Uhr ist im WLAN, `chaosuhr.local` geht aber nicht:** Nimm die angezeigte IP oder suche die Uhr in der DHCP-Liste deines Routers. Geräte in getrennten Netzen können den lokalen Namen unter Umständen nicht auflösen.
- **Bei Beta.3 bewusst wieder ins Setup:** Beim Wemos im laufenden Betrieb dreimal RESET, beim ESP32 dreimal BOOT, jeweils innerhalb von zehn Sekunden. Das öffnet den Setup-Modus und ist kein Werksreset. Für andere Versionen gelten deren [Release-Hinweise](https://github.com/EntenPaule/ChaosUhr/releases).

[Zurück zur Startseite](README.md)

# Hardware auswählen

| | Wemos D1 mini | Klassischer ESP32 |
|---|---|---|
| Chip | ESP8266 | ESP32-WROOM-32 (Buildziel `esp32dev`) |
| Flash | 4 MiB | 4 MiB |
| LED-Datenpin ab Werk | D6 = GPIO12 | GPIO32 |
| Matrix ab Werk | 20 × 15 WS2812B, 300 LEDs | 20 × 15 WS2812B, 300 LEDs |

ESP32-S3, C3 und WT32-Displays sind hier keine Ersatz-Ziele für das klassische ESP32-Image. Schau auf die Board- beziehungsweise Modulbeschriftung, bevor du eine BIN auswählst. Für USB-Flash brauchst du ein USB-Datenkabel, nicht nur ein Ladekabel.

## Matrix anschließen und ausrichten

Unter **System → Matrixgröße & Module** kannst du 8 bis 32 Pixel je Achse und insgesamt höchstens 512 LEDs einstellen. Für zwei 16 × 16-Module nebeneinander wähle 32 × 16 als Gesamtgröße. Modul 1 beginnt bei LED 0 in der Datenkette. Die Drehrichtung gilt von vorne gesehen. Die Inhalte verwenden weiterhin eine logische Fläche von 20 × 15 Pixeln.

Schalte die Versorgung vor dem Verdrahten ab. Der LED-Datenpin geht an **DIN**, nicht an DOUT. Controller und LED-Netzteil brauchen eine gemeinsame Masse. Versorge die Matrix über eine passende 5-V-Stromversorgung, nicht über den 3,3-V-Pin oder den USB-Anschluss des Controllers. Das Softwarelimit ersetzt keine ausreichend dimensionierte Versorgung und Verdrahtung.

Die Firmware erwartet ab Werk oben rechts beginnende Zeilen in Zickzack-Anordnung. Wenn das Bild gespiegelt oder versetzt ist, prüfe zuerst Startpunkt und Zeilenführung in den Matrix-Einstellungen. Ab Version 2.0.10 lässt sich der Datenpin aus einer festen GPIO-Liste wählen. Nach dem Speichern und bestätigten Neustart gilt der neue Pin.

[Weiter: Firmware auswählen und flashen](firmware-und-flashen.md)

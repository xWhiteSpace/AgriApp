Smart Agriculture (Arduino Uno)

Overview
- Sensors: BMP180 (barometer), DHT11 (humidity/temperature), raindrop (analog), photoresistor (LDR, analog)
- Display: I2C LCD1602
- LED: built-in pin 13 for pressure indicator and error blink

Sketch
- Path: ArduinoUno/ArduinoUno.ino
- Serial baud: 9600 (set Serial Monitor accordingly)

Required Libraries (Library Manager)
- Adafruit BMP085/BMP180 Library
- DHT sensor library (Adafruit)
- LiquidCrystal I2C (e.g., by Frank de Brabander)

Wiring (Arduino Uno)
- BMP180 (I2C): VCC→3.3V, GND→GND, SCL→A5, SDA→A4
- DHT11: VCC→5V, GND→GND, DATA→D2 (with 4.7k pull-up to 5V)
- Raindrop: VCC→5V, GND→GND, AOUT→A0 (DOUT not used)
- Photoresistor (3-pin module): VCC→5V, GND→GND, SIG→A1
- LCD1602 (I2C): VCC→5V, GND→GND, SCL→A5, SDA→A4

Function Structure (agr_<module>_<func>)
- Barometer (BMP180): agr_baroBmp180_init/read/disp/scan/fail
- LED: agr_led_init, agr_led_ctrlPres
- Raindrop: agr_rain_init/read/disp/alarm
- Humiture (DHT11): agr_humi_init/read/disp/alarm
- Light (LDR): agr_light_init/read/disp/alarm
- LCD1602: agr_lcd1602_init/disp

Config
- Update thresholds and timings at top of sketch:
  - baro_sealev (hPa), baro_thresh (hPa)
  - humi_thresh_high/low (%)
  - light_thresh_high/low (ADC 0-1023, note: lower value = brighter)
  - cfg_baud (Serial), cfg_delay (ms)

Build & Upload
- Open ArduinoUno/ArduinoUno.ino in Arduino IDE
- Select Board: Arduino Uno, Port: your device
- Tools → Manage Libraries: install required libraries
- Upload, open Serial Monitor at 9600 baud

Lint & Git
- Lint: ./bin/arduino-lint --format text --compliance strict ArduinoUno/ArduinoUno.ino
- Commit: git add ArduinoUno/ArduinoUno.ino && git commit -m "Smart Agriculture update" && git push origin main
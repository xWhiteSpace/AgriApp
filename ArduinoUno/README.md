Smart Agriculture (Arduino Uno)

What it is
- Sensors: BMP180 barometer, DHT11 humiture, raindrop analog, photoresistor (LDR)
- Display: I2C LCD1602 (0x27/0x3F)
- Indicator: Built‑in LED (pin 13)

Sketch
- File: `ArduinoUno.ino`
- Serial baud: 9600
- Update interval: `cfg_delay` ms (default 5000)

Libraries (Library Manager)
- Adafruit BMP085/BMP180
- DHT sensor library (Adafruit)
- LiquidCrystal I2C

Wiring (Uno)
- BMP180 (I2C): VCC→3.3V, GND→GND, SCL→A5, SDA→A4
- DHT11: VCC→5V, GND→GND, DATA→D2 (4.7k pull‑up to VCC)
- Raindrop: VCC→5V, GND→GND, AOUT→A0 (DOUT unused)
- Photoresistor module: VCC→5V, GND→GND, SIG→A1
- LCD1602 (I2C): VCC→5V, GND→GND, SCL→A5, SDA→A4 (shares I2C bus with BMP180)

Function naming (agr_<module>_<func>)
- Barometer: `agr_baroBmp180_init/read/scan/fail`
- LED: `agr_led_init`, `agr_led_ctrlPres`
- Rain: `agr_rain_init/read/disp/alarm`
- Humiture: `agr_humi_init/read/disp/alarm`
- Light: `agr_light_init/read/disp/alarm`
- LCD: `agr_lcd1602_init/disp`

Config knobs (in sketch)
- `baro_sealev` (hPa), `baro_thresh` (LED threshold hPa)
- `humi_thresh_high/low` (%)
- `light_thresh_high/low` (ADC 0‑1023; lower value = brighter)
- `cfg_baud` (Serial), `cfg_delay` (ms)

Build & run
1) Open `ArduinoUno.ino` in Arduino IDE
2) Tools → Board: Arduino Uno; Port: your device
3) Install libraries above
4) Upload; open Serial Monitor at 9600 baud

LCD output
- Line 1: `T:24.8 H:55%`
- Line 2: `P:1012 L:N R:D` (Light N/L/H, Rain Dry/Wet)

Lint & git
- Lint: `./bin/arduino-lint --format text --compliance strict ArduinoUno/ArduinoUno.ino`
- Commit: `git add ArduinoUno/* && git commit -m "Smart Agro docs" && git push`
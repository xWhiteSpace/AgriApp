// Smart Agriculture: Barometer (BMP180) + Raindrop Sensor + Humiture Sensor + Light + LCD + LED
//
// Dependencies (install via Arduino IDE Library Manager):
// - Adafruit BMP085/BMP180 Library
// - DHT sensor library
// - LiquidCrystal I2C (by Frank de Brabander or similar)
//
// Wiring (Arduino Uno):
// 
// BAROMETER (BMP180) - I2C:
// - BMP180 VCC -> 3.3V (preferred). Some breakout boards support 5V; check your module.
// - BMP180 GND -> GND
// - BMP180 SCL -> A5 (I2C SCL on Uno)
// - BMP180 SDA -> A4 (I2C SDA on Uno)
// - I2C pull-ups are typically on the breakout board; no extra resistors usually needed.
// - I2C address: Usually 0x77 (fixed address for BMP180).
//
// RAINDROP SENSOR:
// - Raindrop sensor VCC -> 5V (most sensors work with 5V)
// - Raindrop sensor GND -> GND
// - Raindrop sensor AOUT -> A0 (Analog pin 0)
// - Raindrop sensor DOUT -> Not connected (digital output not used in this code)
//
// HUMITURE SENSOR (DHT11):
// - DHT11 VCC -> 5V
// - DHT11 GND -> GND
// - DHT11 DATA -> Pin 2 (Digital pin 2)
// - Connect 4.7kΩ resistor between DATA and VCC (pull-up resistor)
//
// PHOTORESISTOR (3-pin module):
// - Photoresistor VCC -> 5V
// - Photoresistor GND -> GND
// - Photoresistor SIG -> A1 (Analog pin 1)
// - No external resistor needed (built-in voltage divider)
//
// LED:
// - Uses built-in LED on pin 13 (no external wiring required).
//
// LCD1602 (I2C):
// - LCD VCC -> 5V
// - LCD GND -> GND
// - LCD SCL -> A5 (I2C SCL on Uno)
// - LCD SDA -> A4 (I2C SDA on Uno)
// - Common I2C addresses: 0x27 or 0x3F (code uses 0x27 as detected)

#include <Wire.h>
#include <Adafruit_BMP085.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>

// ============================================================================
// HARDWARE CONFIGURATION
// ============================================================================
const int led_pin = 13;                    // Built-in LED on most Arduino Uno boards
const float baro_sealev = 1012.25f;        // Barometer sea level pressure
const float baro_thresh = 1000.0f;         // Barometer pressure threshold for LED
const int rain_pin = A0;                   // Raindrop sensor analog pin
const int rain_thresh = 500;               // Rain detection threshold (0-1023)
const int humi_pin = 2;                    // Humiture sensor digital pin
const int humi_thresh_high = 80;           // High humidity threshold (%)
const int humi_thresh_low = 30;            // Low humidity threshold (%)
const int light_pin = A1;                  // Photoresistor analog pin
const int light_thresh_low = 800;          // Low light threshold (0-1023) - HIGHER value = DARKER
const int light_thresh_high = 200;         // High light threshold (0-1023) - LOWER value = BRIGHTER
const int cfg_baud = 9600;                 // Serial baud rate
const int cfg_delay = 5000;                // Loop delay time (ms) - 5 seconds

// ============================================================================
// SENSOR INSTANCES
// ============================================================================
Adafruit_BMP085 bmp; // I2C interface
DHT dht(humi_pin, DHT11); // DHT11 sensor on humi_pin (pin 2)
LiquidCrystal_I2C lcd(0x27, 16, 2); // Static instance at detected address 0x27
const uint8_t lcd1602_cols = 16;
const uint8_t lcd1602_rows = 2;

// ============================================================================
// BAROMETER MODULE (BMP180)
// ============================================================================
void agr_baroBmp180_fail() {
  pinMode(led_pin, OUTPUT);
  while (true) {
    digitalWrite(led_pin, HIGH);
    delay(150);
    digitalWrite(led_pin, LOW);
    delay(150);
  }
}

void agr_baroBmp180_scan() {
  Serial.println(F("Starting I2C scan..."));
  Wire.begin();
  Serial.println(F("Wire.begin() completed"));
  for (byte address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    byte error = Wire.endTransmission();
    if (error == 0) {
      Serial.print(F("I2C device found at address 0x"));
      if (address < 16) Serial.print('0');
      Serial.println(address, HEX);
    }
    delay(20); // Increased delay for stability
  }
  Serial.println(F("I2C scan completed"));
}

bool agr_baroBmp180_init() {
  Serial.println(F("Trying to initialize BMP180..."));
  if (bmp.begin()) {
    Serial.println(F("BMP180 found and initialized successfully!"));
    return true;
  }
  Serial.println(F("BMP180 not found"));
  return false;
}

void agr_baroBmp180_read(float* baro_temp, float* baro_pres, float* baro_alt) {
  *baro_temp = bmp.readTemperature();
  *baro_pres = bmp.readPressure() / 100.0f; // Convert Pa to hPa
  *baro_alt = bmp.readAltitude(baro_sealev);
  if (isnan(*baro_temp) || isnan(*baro_pres) || isnan(*baro_alt)) {
    Serial.println(F("BMP180 read failed!"));
    *baro_temp = 0.0f;
    *baro_pres = 0.0f;
    *baro_alt = 0.0f;
  }
  Serial.print(F("BMP180: T="));
  Serial.print(*baro_temp, 1);
  Serial.print(F("C, P="));
  Serial.print(*baro_pres, 1);
  Serial.print(F("hPa, A="));
  Serial.print(*baro_alt, 1);
  Serial.println(F("m"));
}

void agr_baroBmp180_disp(float baro_temp, float baro_pres, float baro_alt) {
  Serial.print(F("Temperature: "));
  Serial.print(baro_temp, 2);
  Serial.print(F(" °C, Pressure: "));
  Serial.print(baro_pres, 2);
  Serial.print(F(" hPa, Altitude: "));
  Serial.print(baro_alt, 2);
  Serial.println(F(" m"));
}

// ============================================================================
// LED MODULE
// ============================================================================
void agr_led_init() {
  pinMode(led_pin, OUTPUT);
  digitalWrite(led_pin, LOW);
}

void agr_led_ctrlPres(float baro_pres) {
  if (baro_pres < baro_thresh) {
    digitalWrite(led_pin, HIGH);
    Serial.println(F("LED ON - Low pressure detected!"));
  } else {
    digitalWrite(led_pin, LOW);
    Serial.println(F("LED OFF - Normal pressure"));
  }
}

// ============================================================================
// RAINDROP SENSOR MODULE
// ============================================================================
void agr_rain_init() {
  pinMode(rain_pin, INPUT);
  Serial.println(F("Raindrop sensor initialized on pin A0"));
}

void agr_rain_read(int* rain_val, bool* rain_state) {
  *rain_val = analogRead(rain_pin);
  *rain_state = (*rain_val < rain_thresh); // True if rain detected
  Serial.print(F("Rain: "));
  Serial.print(*rain_val);
  Serial.println(*rain_state ? F(" (WET)") : F(" (DRY)"));
}

void agr_rain_disp(int rain_val, bool rain_state) {
  Serial.print(F("Rain sensor: "));
  Serial.print(rain_val);
  Serial.print(F(" ("));
  Serial.print(rain_state ? F("WET") : F("DRY"));
  Serial.println(F(")"));
}

void agr_rain_alarm(bool rain_state) {
  if (rain_state) {
    Serial.println(F("⚠️  RAIN DETECTED! Cover your plants!"));
  }
}

// ============================================================================
// HUMITURE SENSOR MODULE
// ============================================================================
void agr_humi_init() {
  dht.begin();
  delay(2000); // DHT11 needs time to stabilize
  Serial.println(F("DHT11 humiture sensor initialized on pin 2"));
}

void agr_humi_read(float* humi_temp, float* humi_humid) {
  *humi_humid = dht.readHumidity();
  delay(200); // Stabilize DHT11
  *humi_temp = dht.readTemperature();
  if (isnan(*humi_humid) || isnan(*humi_temp)) {
    Serial.println(F("DHT11 read failed!"));
    *humi_humid = 0.0f;
    *humi_temp = 0.0f;
  }
  Serial.print(F("DHT11: H="));
  Serial.print(*humi_humid, 1);
  Serial.print(F("%, T="));
  Serial.print(*humi_temp, 1);
  Serial.println(F("C"));
}

void agr_humi_disp(float humi_temp, float humi_humid) {
  Serial.print(F("Humidity: "));
  Serial.print(humi_humid, 1);
  Serial.print(F("%, Temperature: "));
  Serial.print(humi_temp, 1);
  Serial.println(F("°C"));
}

void agr_humi_alarm(float humi_humid) {
  if (humi_humid > humi_thresh_high) {
    Serial.println(F("⚠️  HIGH HUMIDITY! Risk of mold/fungus!"));
  } else if (humi_humid < humi_thresh_low) {
    Serial.println(F("⚠️  LOW HUMIDITY! Plants need water!"));
  }
}

// ============================================================================
// PHOTORESISTOR MODULE
// ============================================================================
void agr_light_init() {
  pinMode(light_pin, INPUT);
  Serial.println(F("Photoresistor sensor initialized on pin A1"));
}

void agr_light_read(int* light_val, int* light_state) {
  *light_val = analogRead(light_pin);
  // Determine light state: 0=low, 1=normal, 2=high
  // Note: Lower analog values = BRIGHTER light (photoresistor behavior)
  if (*light_val > light_thresh_low) {
    *light_state = 0; // Low light (dark) - HIGH analog value
  } else if (*light_val < light_thresh_high) {
    *light_state = 2; // High light (bright) - LOW analog value
  } else {
    *light_state = 1; // Normal light - MEDIUM analog value
  }
  Serial.print(F("Light: "));
  Serial.print(*light_val);
  Serial.print(F(" ("));
  switch(*light_state) {
    case 0: Serial.print(F("LOW")); break;
    case 1: Serial.print(F("NORMAL")); break;
    case 2: Serial.print(F("HIGH")); break;
  }
  Serial.println(F(")"));
}

void agr_light_disp(int light_val, int light_state) {
  Serial.print(F("Light sensor: "));
  Serial.print(light_val);
  Serial.print(F(" ("));
  switch(light_state) {
    case 0: Serial.print(F("LOW")); break;
    case 1: Serial.print(F("NORMAL")); break;
    case 2: Serial.print(F("HIGH")); break;
  }
  Serial.println(F(")"));
}

void agr_light_alarm(int light_state) {
  switch(light_state) {
    case 0: // Low light
      Serial.println(F("⚠️  LOW LIGHT! Plants may not grow well!"));
      break;
    case 2: // High light
      Serial.println(F("⚠️  HIGH LIGHT! Risk of plant stress!"));
      break;
    case 1: // Normal light
      Serial.println(F("✅ Optimal light conditions for plants"));
      break;
  }
}

// ============================================================================
// LCD1602 (I2C) MODULE
// ============================================================================
bool agr_lcd1602_init() {
  Wire.begin();
  // Try common I2C addresses
  const uint8_t cand[2] = {0x27, 0x3F};
  uint8_t found = 0;
  for (uint8_t i = 0; i < 2; i++) {
    Wire.beginTransmission(cand[i]);
    if (Wire.endTransmission() == 0) {
      found = cand[i];
      break;
    }
  }
  if (found == 0) {
    Serial.println(F("LCD1602 not found at 0x27/0x3F"));
    return false;
  }
  Serial.print(F("Attempting LCD init at 0x"));
  Serial.println(found, HEX);
  lcd.init();
  lcd.backlight();
  Serial.println(F("LCD initialized successfully"));
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(F("Smart Agro Ready"));
  lcd.setCursor(0, 1);
  lcd.print(F("LCD @0x"));
  if (found < 16) lcd.print('0');
  lcd.print(found, HEX);
  lcd.display();
  delay(2000); // Show initial message
  return true;
}

void agr_lcd1602_disp(float baro_temp, float baro_pres, float humi_humid, int light_state, bool rain_state) {
  Serial.print(F("Updating LCD: T="));
  Serial.print(baro_temp, 1);
  Serial.print(F(" P="));
  Serial.print(baro_pres, 1);
  Serial.print(F(" H="));
  Serial.print(humi_humid, 0);
  Serial.print(F(" R="));
  Serial.println(rain_state ? 'W' : 'D');
  lcd.clear();
  lcd.setCursor(0, 0);
  if (isnan(baro_temp)) baro_temp = 0.0f;
  lcd.print(F("T:"));
  lcd.print(baro_temp, 1);
  lcd.print(F(" H:"));
  if (isnan(humi_humid)) humi_humid = 0.0f;
  lcd.print(humi_humid, 0);
  lcd.print(F("%"));
  lcd.setCursor(0, 1);
  if (isnan(baro_pres)) baro_pres = 0.0f;
  lcd.print(F("P:"));
  lcd.print((int)baro_pres);
  lcd.print(F(" L:"));
  switch (light_state) {
    case 0: lcd.print('L'); break;
    case 2: lcd.print('H'); break;
    default: lcd.print('N'); break;
  }
  lcd.print(F(" R:"));
  if (rain_state) {
    lcd.print("WET");
  } else {
    lcd.print("DRY");
  }
  lcd.display();
}

// ============================================================================
// MAIN SETUP AND LOOP
// ============================================================================
void setup() {
  agr_led_init();
  Serial.begin(cfg_baud);
  delay(1000);
  Serial.println(F("=== ARDUINO STARTING ==="));
  Serial.println(F("Testing Serial communication..."));
  agr_baroBmp180_scan();
  if (!agr_baroBmp180_init()) {
    Serial.println(F("BMP180 not found. Check wiring and power."));
    agr_baroBmp180_fail();
  }
  agr_rain_init();
  agr_humi_init();
  agr_light_init();
  agr_lcd1602_init();
  Serial.println(F("BMP180 initialized."));
  Serial.println(F("Raindrop sensor initialized."));
  Serial.println(F("Humiture sensor initialized."));
  Serial.println(F("Photoresistor sensor initialized."));
  Serial.println(F("--- Smart Agriculture: Barometer + Rain + Humiture + Light + LCD + LED ---"));
  // Initial sensor read and display
  float baro_temp0, baro_pres0, baro_alt0;
  agr_baroBmp180_read(&baro_temp0, &baro_pres0, &baro_alt0);
  int rain_val0; bool rain_state0;
  agr_rain_read(&rain_val0, &rain_state0);
  float humi_temp0, humi_humid0;
  agr_humi_read(&humi_temp0, &humi_humid0);
  int light_val0, light_state0;
  agr_light_read(&light_val0, &light_state0);
  agr_lcd1602_disp(baro_temp0, baro_pres0, humi_humid0, light_state0, rain_state0);
}

void loop() {
  Serial.println(F("--- Reading sensor ---"));
  // Read sensor values
  float baro_temp, baro_pres, baro_alt;
  agr_baroBmp180_read(&baro_temp, &baro_pres, &baro_alt);
  // Read raindrop sensor
  int rain_val;
  bool rain_state;
  agr_rain_read(&rain_val, &rain_state);
  // Read humiture sensor
  float humi_temp, humi_humid;
  agr_humi_read(&humi_temp, &humi_humid);
  // Read photoresistor sensor
  int light_val, light_state;
  agr_light_read(&light_val, &light_state);
  // Display raw readings
  agr_baroBmp180_disp(baro_temp, baro_pres, baro_alt);
  agr_rain_disp(rain_val, rain_state);
  agr_humi_disp(humi_temp, humi_humid);
  agr_light_disp(light_val, light_state);
  // Control LED based on pressure
  agr_led_ctrlPres(baro_pres);
  // Rain alarm
  agr_rain_alarm(rain_state);
  // Humidity alarm
  agr_humi_alarm(humi_humid);
  // Light alarm
  agr_light_alarm(light_state);
  // Update LCD
  agr_lcd1602_disp(baro_temp, baro_pres, humi_humid, light_state, rain_state);
  Serial.println(F("--- End reading ---"));
  delay(cfg_delay);
}
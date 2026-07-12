/*
 * Smart Irrigation System
 * Arduino Uno (ATmega328P) based closed-loop irrigation controller
 *
 * Reads soil moisture, rain, temperature/humidity, and real-time clock
 * data, then drives a 12V solenoid valve (via a 5V relay) to irrigate
 * only when the soil is dry AND it is not raining.
 *
 * Hardware:
 *   - Capacitive soil moisture sensor -> A0 (analog)
 *   - Rain detection module           -> A1 (analog)
 *   - DHT11 temperature/humidity      -> D2  (1-wire digital)
 *   - DS1307 RTC                      -> I2C (A4 SDA / A5 SCL)
 *   - 16x2 I2C LCD (PCF8574 backpack) -> I2C (A4 SDA / A5 SCL), addr 0x27
 *   - 5V relay (channel 1)            -> D7  (drives 12V solenoid valve)
 *
 * NOTE: Pin assignments and the I2C LCD address (0x27) are the common
 * defaults for this hardware set. Verify against your actual wiring
 * before flashing, and adjust the #defines below if different.
 *
 * Libraries required (Arduino IDE Library Manager):
 *   - DHT sensor library (Adafruit)
 *   - RTClib (Adafruit)
 *   - LiquidCrystal_I2C
 */

#include <DHT.h>
#include <Wire.h>
#include <RTClib.h>
#include <LiquidCrystal_I2C.h>

// ---------- Pin definitions ----------
#define SOIL_SENSOR_PIN   A0
#define RAIN_SENSOR_PIN   A1
#define DHT_PIN           2
#define RELAY_PIN         7

#define DHT_TYPE          DHT11

// ---------- Calibrated thresholds (from testing, see project report) ----------
#define DRY_THRESHOLD     571   // soil reading ABOVE this  => soil is DRY
#define RAIN_THRESHOLD    800   // rain reading BELOW this  => it is RAINING

// ---------- System states ----------
enum SystemState { STATE_WATERING, STATE_SOIL_OK, STATE_RAINING };

DHT dht(DHT_PIN, DHT_TYPE);
RTC_DS1307 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // valve closed by default

  dht.begin();
  lcd.init();
  lcd.backlight();

  if (!rtc.begin()) {
    Serial.println(F("RTC not found - check wiring."));
  }
  if (!rtc.isrunning()) {
    // Sets RTC to the date/time this sketch was compiled.
    // Comment this out after the first upload so the RTC keeps its own time.
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  lcd.setCursor(0, 0);
  lcd.print(F("Smart Irrigation"));
  lcd.setCursor(0, 1);
  lcd.print(F("System Booting.."));
  delay(1500);
  lcd.clear();
}

void loop() {
  int soilReading = analogRead(SOIL_SENSOR_PIN);
  int rainReading = analogRead(RAIN_SENSOR_PIN);
  float humidity = dht.readHumidity();
  float tempC = dht.readTemperature();
  DateTime now = rtc.now();

  SystemState state = decideState(soilReading, rainReading);
  applyOutputs(state);

  logToSerial(soilReading, rainReading, tempC, humidity, now, state);
  updateLCD(state, tempC, humidity);

  delay(2000); // poll every 2 seconds
}

// Rain detection has priority over soil dryness: never water while it's
// raining, even if the soil reads dry.
SystemState decideState(int soilReading, int rainReading) {
  if (rainReading < RAIN_THRESHOLD) {
    return STATE_RAINING;
  }
  if (soilReading > DRY_THRESHOLD) {
    return STATE_WATERING;
  }
  return STATE_SOIL_OK;
}

void applyOutputs(SystemState state) {
  digitalWrite(RELAY_PIN, state == STATE_WATERING ? HIGH : LOW);
}

void updateLCD(SystemState state, float tempC, float humidity) {
  lcd.setCursor(0, 0);
  switch (state) {
    case STATE_WATERING: lcd.print(F("Status: WATERING")); break;
    case STATE_SOIL_OK:  lcd.print(F("Status: SOIL OK  ")); break;
    case STATE_RAINING:  lcd.print(F("Status: RAINING  ")); break;
  }

  lcd.setCursor(0, 1);
  if (!isnan(tempC) && !isnan(humidity)) {
    lcd.print(tempC, 0);
    lcd.print((char)223); // degree symbol
    lcd.print(F("C  "));
    lcd.print(humidity, 0);
    lcd.print(F("%RH"));
  } else {
    lcd.print(F("Sensor Error    "));
  }
}

void logToSerial(int soilReading, int rainReading, float tempC, float humidity,
                  const DateTime &now, SystemState state) {
  Serial.print(now.hour()); Serial.print(':'); Serial.print(now.minute());
  Serial.print(" | Soil="); Serial.print(soilReading);
  Serial.print(" Rain="); Serial.print(rainReading);
  Serial.print(" Temp="); Serial.print(tempC);
  Serial.print("C Hum="); Serial.print(humidity);
  Serial.print("% | State=");
  switch (state) {
    case STATE_WATERING: Serial.println(F("WATERING")); break;
    case STATE_SOIL_OK:  Serial.println(F("SOIL OK")); break;
    case STATE_RAINING:  Serial.println(F("RAINING")); break;
  }
}

/*
  Automated Greenhouse Monitoring and Control System

  Sensors:   DHT22 (temperature and humidity), LDR (light level),
             capacitive soil moisture sensor
  Actuators: water pump (switched by a TIP120 transistor),
             grow-light LED, watering indicator LED
  Output:    all readings and the system status are printed
             to the Serial Monitor
*/

#include <DHT.h>

// ---------------- Pin definitions ----------------
#define DHT_PIN        27   // DHT22 data pin
#define LDR_PIN        34   // LDR voltage divider (analogue input)
#define SOIL_PIN       35   // soil moisture sensor signal (analogue input)
#define PUMP_PIN       16   // TIP120 base, through a 1k resistor
#define LIGHT_LED_PIN  18   // grow-light LED
#define WATER_LED_PIN  19   // watering indicator LED

#define DHT_TYPE DHT22

// ---------------- Thresholds ----------------
// Soil sensor: a HIGHER value means DRIER soil
// (measured: about 2445 in dry air, about 1420 in water)
const int SOIL_DRY_LEVEL = 2100;   // switch the pump ON above this value
const int SOIL_WET_LEVEL = 1700;   // switch the pump OFF below this value

// LDR: a LOWER value means LESS light
// (measured: about 1660 in room light, about 300 when covered)
const int DARK_LEVEL   = 900;      // switch the grow light ON below this value
const int BRIGHT_LEVEL = 1200;     // switch the grow light OFF above this value

// Temperature warning level in degrees Celsius
const float HIGH_TEMP_LEVEL = 30.0;

// ---------------- Timing ----------------
const unsigned long READ_INTERVAL   = 2000;  // read the sensors every 2 seconds
const unsigned long MIN_SWITCH_TIME = 6000;  // the pump must stay ON or OFF for at least 6 seconds

// ---------------- System state ----------------
bool pumpOn = false;                // true when the pump is running
bool growLightOn = false;           // true when the grow light is on
unsigned long lastPumpChange = 0;   // time (in ms) when the pump last changed state

DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(PUMP_PIN, OUTPUT);
  pinMode(LIGHT_LED_PIN, OUTPUT);
  pinMode(WATER_LED_PIN, OUTPUT);

  // Start with every actuator switched off
  digitalWrite(PUMP_PIN, LOW);
  digitalWrite(LIGHT_LED_PIN, LOW);
  digitalWrite(WATER_LED_PIN, LOW);

  Serial.println("Greenhouse system started");
}

void loop() {
  // 1. Read all the sensors
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int lightValue = analogRead(LDR_PIN);
  int soilValue = analogRead(SOIL_PIN);

  // 2. Pump control: two thresholds (hysteresis) and a minimum switching time
  unsigned long now = millis();                                 // time since start-up in ms
  bool enoughTimePassed = (now - lastPumpChange) >= MIN_SWITCH_TIME;

  if (pumpOn == false && soilValue > SOIL_DRY_LEVEL && enoughTimePassed) {
    pumpOn = true;
    lastPumpChange = now;
    Serial.println(">> Soil is dry: pump switched ON");
  } else if (pumpOn == true && soilValue < SOIL_WET_LEVEL && enoughTimePassed) {
    pumpOn = false;
    lastPumpChange = now;
    Serial.println(">> Soil is wet enough: pump switched OFF");
  }

  if (pumpOn) {
    digitalWrite(PUMP_PIN, HIGH);
    digitalWrite(WATER_LED_PIN, HIGH);   // the indicator LED shows that watering is active
  } else {
    digitalWrite(PUMP_PIN, LOW);
    digitalWrite(WATER_LED_PIN, LOW);
  }

  // 3. Grow-light control: two thresholds (hysteresis)
  if (growLightOn == false && lightValue < DARK_LEVEL) {
    growLightOn = true;
    Serial.println(">> Too dark: grow light switched ON");
  } else if (growLightOn == true && lightValue > BRIGHT_LEVEL) {
    growLightOn = false;
    Serial.println(">> Enough light: grow light switched OFF");
  }

  if (growLightOn) {
    digitalWrite(LIGHT_LED_PIN, HIGH);
  } else {
    digitalWrite(LIGHT_LED_PIN, LOW);
  }

  // 4. Temperature warning (the DHT22 returns "nan" if the reading failed)
  if (!isnan(temperature) && temperature > HIGH_TEMP_LEVEL) {
    Serial.println("!! Warning: temperature is too high for the plants");
  }

  // 5. Print all readings and the system status to the Serial Monitor
  Serial.print("Temp: ");
  if (isnan(temperature)) {
    Serial.print("error");
  } else {
    Serial.print(temperature);
    Serial.print(" C");
  }

  Serial.print(" | Humidity: ");
  if (isnan(humidity)) {
    Serial.print("error");
  } else {
    Serial.print(humidity);
    Serial.print(" %");
  }

  Serial.print(" | Light: ");
  Serial.print(lightValue);
  Serial.print(" | Soil: ");
  Serial.print(soilValue);

  Serial.print(" | Pump: ");
  if (pumpOn) {
    Serial.print("ON");
  } else {
    Serial.print("OFF");
  }

  Serial.print(" | Grow light: ");
  if (growLightOn) {
    Serial.println("ON");
  } else {
    Serial.println("OFF");
  }

  delay(READ_INTERVAL);   // the DHT22 needs about 2 seconds between readings
}

#include <Arduino.h>
#include <DHT.h>

// ESP32 DevKit V1. Use ADC1 GPIO34 so Wi-Fi can be enabled later.
constexpr int SOIL_PIN = 34;
constexpr int DHT_PIN = 4;
constexpr int RELAY_PIN = 26;
constexpr int SOIL_DRY = 3000; // Calibrate in your soil!
constexpr int SOIL_WET = 1400; // Calibrate in your soil!
constexpr int START_WATERING_BELOW = 35;
constexpr int STOP_WATERING_ABOVE = 45; // Hysteresis prevents relay chatter.
constexpr unsigned long MAX_PUMP_MS = 10000;
constexpr bool RELAY_ACTIVE_LOW = true;
#define DHTTYPE DHT22
DHT dht(DHT_PIN, DHTTYPE);
bool pumpOn = false;
unsigned long pumpStarted = 0;

void setPump(bool on) {
  pumpOn = on;
  digitalWrite(RELAY_PIN, (on ^ RELAY_ACTIVE_LOW) ? HIGH : LOW);
  if (on) pumpStarted = millis();
}
int soilPercent(int raw) {
  // Higher ADC often means drier soil; clamp calibrated endpoints.
  long pct = map(raw, SOIL_DRY, SOIL_WET, 0, 100);
  return constrain((int)pct, 0, 100);
}
void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  setPump(false); // Safe default: pump OFF at boot.
  analogReadResolution(12);
  dht.begin();
}
void loop() {
  int raw = analogRead(SOIL_PIN);
  int moisture = soilPercent(raw);
  float tempC = dht.readTemperature();
  float humidity = dht.readHumidity();
  if (moisture < START_WATERING_BELOW && !pumpOn) setPump(true);
  if (moisture > STOP_WATERING_ABOVE && pumpOn) setPump(false);
  if (pumpOn && millis() - pumpStarted >= MAX_PUMP_MS) setPump(false);
  Serial.printf("soil_raw=%d soil=%d%% temp=%.1fC humidity=%.1f%% pump=%s\n",
                raw, moisture, tempC, humidity, pumpOn ? "ON" : "OFF");
  delay(2000);
}

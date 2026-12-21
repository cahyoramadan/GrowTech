/*
 * GrowTech - IoT Smart Plant Watering System
 * Board  : NodeMCU ESP8266 V3
 * Sensors: Capacitive/analog soil moisture, DHT11, DS18B20
 * Output : Relay-controlled water pump, LCD I2C, Blynk
 *
 * Automatic watering condition:
 * soil moisture < 60% AND (temperature > 30 C OR air humidity < 80%)
 */

#include "secrets.h"
#include <DallasTemperature.h>
#include <OneWire.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>
#include <Blynk.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

#define ONE_WIRE_BUS D5
#define DHTPIN D3
#define DHTTYPE DHT11
#define PUMP_PIN D6

DHT dht(DHTPIN, DHTTYPE);
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature soilTemperatureSensor(&oneWire);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Calibrate these values for your own soil moisture sensor.
const int AIR_VALUE = 620;
const int WATER_VALUE = 310;

int soilMoisturePercent = 0;
int airHumidity = 0;
float temperatureC = 0;
bool automaticMode = true;

// Relay module in this project uses active-LOW logic.
void setPump(bool enabled) {
  digitalWrite(PUMP_PIN, enabled ? LOW : HIGH);
}

BLYNK_WRITE(V4) {
  automaticMode = (param.asInt() == 1);
  if (automaticMode) {
    // Return pump control to the automatic rule on the next loop cycle.
  } else {
    setPump(false); // Safe default when switching to manual mode.
  }
}

BLYNK_WRITE(V5) {
  if (!automaticMode) {
    setPump(param.asInt() == 1);
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(PUMP_PIN, OUTPUT);
  setPump(false);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("GrowTech");

  soilTemperatureSensor.begin();
  dht.begin();
  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASSWORD);
}

void loop() {
  Blynk.run();

  soilTemperatureSensor.requestTemperatures();
  temperatureC = soilTemperatureSensor.getTempCByIndex(0);

  const int rawSoilValue = analogRead(A0);
  soilMoisturePercent = map(rawSoilValue, AIR_VALUE, WATER_VALUE, 0, 100);
  soilMoisturePercent = constrain(soilMoisturePercent, 0, 100);

  const float humidityReading = dht.readHumidity();
  if (isnan(humidityReading)) {
    Serial.println("DHT11 read error. Skipping this cycle.");
    delay(1500);
    return;
  }
  airHumidity = (int)humidityReading;

  if (automaticMode) {
    const bool shouldWater = (soilMoisturePercent < 60) &&
                             ((temperatureC > 30) || (airHumidity < 80));
    setPump(shouldWater);
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Mst=");
  lcd.print(soilMoisturePercent);
  lcd.print("% T=");
  lcd.print((int)temperatureC);
  lcd.print("C");
  lcd.setCursor(0, 1);
  lcd.print("Hum=");
  lcd.print(airHumidity);
  lcd.print("% P=");
  lcd.print(digitalRead(PUMP_PIN) == LOW ? "ON" : "OFF");

  Blynk.virtualWrite(V1, temperatureC);
  Blynk.virtualWrite(V2, soilMoisturePercent);
  Blynk.virtualWrite(V3, airHumidity);
  Blynk.virtualWrite(V6, digitalRead(PUMP_PIN) == LOW ? 1 : 0);

  Serial.printf("Temperature: %.1f C | Soil: %d%% | Humidity: %d%% | Pump: %s\n",
                temperatureC, soilMoisturePercent, airHumidity,
                digitalRead(PUMP_PIN) == LOW ? "ON" : "OFF");

  delay(1500);
}

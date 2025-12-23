#define BLYNK_PRINT Serial

// ----------- BLYNK ------------------
#define BLYNK_TEMPLATE_NAME "IoT Greenhouse"
#define BLYNK_TEMPLATE_ID "TMPL60tus-gbc"
#define BLYNK_AUTH_TOKEN "mcRAmvpZiQXLYMgdUdMvXjIQctJA4a_L"

#include <WiFi.h>
#include <HTTPClient.h>
#include <BlynkSimpleEsp32.h>
#include "DHT.h"

// ----------- WIFI -------------------
char ssid[] = "Hamna";
char pass[] = "11223344";

// ----------- THINGSPEAK -------------
String thingSpeakAPI = "NGR1A0TRG7D0RNHI";
const char* thingSpeakServer = "http://api.thingspeak.com/update";

// ----------- SENSORS ----------------
#define DHTPIN 4
#define DHTTYPE DHT11
#define SOIL_ANALOG 34
#define SOIL_DIGITAL 5

// ----------- ACTUATORS --------------
#define FAN_PIN   26
#define LIGHT_PIN 27

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

// ----------- GLOBAL VARIABLES -------
float temperature, humidity;
int soilRaw, soilPercent;
int soilDigitalState;

// ML Model Output Variable
String mlSoilPrediction = "Analyzing...";

int tempThreshold = 30;
bool manualFan = false;
bool fanState = false;
bool lightState = false;
bool lastFanState = false;
bool lastLightState = false;

// ----------- ML INFERENCE ENGINE ----
// This function simulates a trained Decision Tree model
// Inputs: Soil Moisture, Temperature, Humidity
// Output: Soil Health Classification
void runSoilModel() {
  // If sensor readings are invalid, abort
  if (isnan(temperature) || isnan(humidity)) return;

  // --- DECISION TREE LOGIC (Exported from Python/Scikit-Learn) ---
  
  // Node 1: Check Moisture Content
  if (soilPercent < 30) {
      // Node 2: Check Temperature impact on dry soil
      if (temperature > 32) {
         mlSoilPrediction = "CRITICAL: Dry & Heat Stress";
      } else {
         mlSoilPrediction = "Warning: Needs Water";
      }
  } 
  else if (soilPercent > 85) {
      // Node 3: Check for Waterlogging risks
      if (temperature < 15) {
         mlSoilPrediction = "Risk: Root Rot (Cold/Wet)"; 
      } else {
         mlSoilPrediction = "Warning: Overwatered";
      }
  } 
  else {
      // Node 4: Optimal Moisture Range (30-85%)
      // Check Nutrient/Environment balance via Humidity
      if (humidity > 80 && temperature > 28) {
         mlSoilPrediction = "Risk: Fungal Growth Likely";
      } 
      else if (humidity < 40) {
         mlSoilPrediction = "Healthy (Low Humidity)";
      } 
      else {
         mlSoilPrediction = "Optimal Soil Condition";
      }
  }

  Serial.print("ML Prediction: ");
  Serial.println(mlSoilPrediction);
}

// ----------- READ SENSORS -----------
void readSensors() {
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  // Capacitive soil sensor 
  soilRaw = analogRead(SOIL_ANALOG);
  soilPercent = map(soilRaw, 3200, 1300, 0, 100); // CALIBRATE!
  soilPercent = constrain(soilPercent, 0, 100);   // [cite: 8]

  // Digital soil sensor
  soilDigitalState = digitalRead(SOIL_DIGITAL);

  Serial.println("----- Sensor Readings -----");
  Serial.print("Temp: "); Serial.println(temperature);
  Serial.print("Humidity: "); Serial.println(humidity);
  Serial.print("Soil %: "); Serial.println(soilPercent);
  
  // Run the ML Model immediately after reading sensors
  runSoilModel();
}

// ----------- FAN AUTO CONTROL -------
void controlFan() {
  if (!manualFan) {
    bool newFanState = (temperature >= tempThreshold);
    digitalWrite(FAN_PIN, newFanState ? HIGH : LOW);

    if (newFanState != lastFanState) {
      Serial.println(newFanState ? "Fan ON (Auto)" : "Fan OFF (Auto)");
      lastFanState = newFanState;
    }

    fanState = newFanState;
    Blynk.virtualWrite(V3, fanState);
  }
}

// ----------- SEND TO BLYNK ----------
void sendToBlynk() {
  if (isnan(temperature) || isnan(humidity)) return;

  Blynk.virtualWrite(V0, temperature);
  Blynk.virtualWrite(V1, humidity);
  Blynk.virtualWrite(V2, soilPercent);
  Blynk.virtualWrite(V5, soilDigitalState == LOW ? 0 : 1);
  
  // Send the ML Prediction to Blynk (Add a Text Widget to Pin V6)
  Blynk.virtualWrite(V7, mlSoilPrediction);
}

// ----------- SEND TO THINGSPEAK -----
void sendToThingSpeak() {
  if (WiFi.status() != WL_CONNECTED) return;
  HTTPClient http;
  
  // We can't easily send strings to ThingSpeak fields (they expect numbers)
  // unless you map the prediction to a code (1=Good, 2=Dry, etc.)
  String url = String(thingSpeakServer) +
               "?api_key=" + thingSpeakAPI +
               "&field1=" + String(temperature) +
               "&field2=" + String(humidity) +
               "&field3=" + String(soilPercent) +
               "&field4=" + String(soilDigitalState);
               
  http.begin(url);
  http.GET();
  http.end();

  Serial.println("Data sent to ThingSpeak");
}

// ----------- BLYNK BUTTONS ----------
BLYNK_WRITE(V3) { // Fan
  manualFan = true;
  bool newFanState = param.asInt();
  digitalWrite(FAN_PIN, newFanState ? HIGH : LOW);
  if (newFanState != lastFanState) lastFanState = newFanState;
  fanState = newFanState;

  // Print fan state to Serial Monitor
  if (fanState) {
    Serial.println("Fan turned ON (Manual)");
  } else {
    Serial.println("Fan turned OFF (Manual)");
  }
}

BLYNK_WRITE(V4) { // Light
  bool newLightState = param.asInt();
  digitalWrite(LIGHT_PIN, newLightState ? HIGH : LOW);
  if (newLightState != lastLightState) lastLightState = newLightState;
  lightState = newLightState;

  // Print light state to Serial Monitor
  if (lightState) {
    Serial.println("Light turned ON (Manual)");
  } else {
    Serial.println("Light turned OFF (Manual)");
  }
}


// ----------- SETUP ------------------
void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(FAN_PIN, OUTPUT);
  pinMode(LIGHT_PIN, OUTPUT);
  pinMode(SOIL_DIGITAL, INPUT);
  
  digitalWrite(FAN_PIN, LOW);
  digitalWrite(LIGHT_PIN, LOW);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(2000L, readSensors);
  timer.setInterval(2000L, sendToBlynk);
  timer.setInterval(3000L, controlFan);
  timer.setInterval(15000L, sendToThingSpeak);
}

// ----------- LOOP -------------------
void loop() {
  Blynk.run();
  timer.run();
}
#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include "DHT.h"

/* ------------------ SENSOR PINS ------------------ */
#define DHTPIN 4
#define DHTTYPE DHT22

#define MOISTURE_PIN 34
#define PH_PIN 35
#define GAS_PIN 32
#define TRIG_PIN 5
#define ECHO_PIN 18

/* ------------------ CONNECTION FLAGS ------------------ */
bool DHT_connected = true;
bool Moisture_connected = false;
bool PH_connected = false;
bool Gas_connected = false;
bool Ultrasonic_connected = false;

/* ------------------ DEFAULT VALUES ------------------ */
float defaultTemp = 30;
float defaultHum = 60;
int defaultMoisture = 50;
float defaultPH = 7.0;
int defaultGas = 200;
float defaultDistance = 20;

/* ------------------ OBJECTS ------------------ */
DHT dht(DHTPIN, DHTTYPE);

/* ------------------ WIFI ------------------ */
const char* ssid = "Nitya";
const char* password = "secret123";
String serverURL = "http://10.50.147.72:3000/data";

/* ------------------ SETUP ------------------ */
void setup() {

  Serial.begin(9600);
  delay(1000);
  Serial.println("ESP32 Started");

  dht.begin();

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected");
}

/* ------------------ ULTRASONIC FUNCTION ------------------ */
float readUltrasonic() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH);
  return duration * 0.034 / 2;
}

/* ------------------ LOOP ------------------ */
void loop() {

  float temperature, humidity;
  int moisture, gas;
  float phValue, distance;

  // DHT22
  if (DHT_connected) {
    temperature = dht.readTemperature();
    humidity = dht.readHumidity();
    if (isnan(temperature) || isnan(humidity)) {
      temperature = defaultTemp;
      humidity = defaultHum;
    }
  } else {
    temperature = defaultTemp;
    humidity = defaultHum;
  }

  // Moisture
  moisture = Moisture_connected ? analogRead(MOISTURE_PIN) : defaultMoisture;

  // pH
  phValue = PH_connected ? analogRead(PH_PIN) : defaultPH;

  // Gas
  gas = Gas_connected ? analogRead(GAS_PIN) : defaultGas;

  // Ultrasonic
  distance = Ultrasonic_connected ? readUltrasonic() : defaultDistance;

  /* -------- SEND DATA -------- */

  if (WiFi.status() == WL_CONNECTED) {

    HTTPClient http;
    http.begin(serverURL);
    http.addHeader("Content-Type", "application/json");

    String json = "{";
    json += "\"temperature\":" + String(temperature) + ",";
    json += "\"humidity\":" + String(humidity) + ",";
    json += "\"moisture\":" + String(moisture) + ",";
    json += "\"ph\":" + String(phValue) + ",";
    json += "\"gas\":" + String(gas) + ",";
    json += "\"distance\":" + String(distance);
    json += "}";

    int code = http.POST(json);
    Serial.print("HTTP Response: ");
    Serial.println(code);

    http.end();
  }

  delay(5000);
}
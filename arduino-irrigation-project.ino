/*************************************************************
   SMART IRRIGATION USING ESP8266 + BLYNK 2.0
*************************************************************/
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Smart Irrigation"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>

// ---------- WIFI ----------
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

// ---------- DHT SETTINGS ----------
#define DHTPIN D4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ---------- PIN SETTINGS ----------
int soilPin = A0;       // Soil Moisture
int relayPin = D5;      // Relay control

// ---------- VARIABLES ----------
int soilValue = 0;
int threshold = 450;    // Dry level (adjust as needed)

// Manual pump control from Blynk
bool pumpManual = false; 
bool pumpState = false;

// ---------- V1: MANUAL PUMP SWITCH ----------
BLYNK_WRITE(V1)
{
  pumpManual = param.asInt();   // 1 = ON, 0 = OFF
  pumpState = pumpManual;

  digitalWrite(relayPin, pumpState ? LOW : HIGH);
}

void setup()
{
  Serial.begin(9600);

  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, HIGH);   // Pump initially OFF

  dht.begin();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop()
{
  Blynk.run();

  // Read DHT11
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  // Read soil moisture
  soilValue = analogRead(soilPin);

  // Send to Blynk
  Blynk.virtualWrite(V2, soilValue);
  Blynk.virtualWrite(V3, t);
  Blynk.virtualWrite(V4, h);

  Serial.print("Soil: ");
  Serial.print(soilValue);
  Serial.print(" | Temp: ");
  Serial.print(t);
  Serial.print("°C | Hum: ");
  Serial.println(h);

  // AUTOMATIC MODE WATERING
  if (!pumpManual) {               // Only auto if manual mode is off
    if (soilValue < threshold) {
      pumpState = true;
    } else {
      pumpState = false;
    }
    digitalWrite(relayPin, pumpState ? LOW : HIGH);
    Blynk.virtualWrite(V1, pumpState);
  }

  delay(1000);
}
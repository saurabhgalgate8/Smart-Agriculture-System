#define BLYNK_TEMPLATE_ID "TMPL3XHIZAjOl"
#define BLYNK_TEMPLATE_NAME "smart agri"
#define BLYNK_AUTH_TOKEN "uSLuu6g7Bgbl2KWkaDk5rssMEBpDcyLs"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>
#include <AceButton.h>
using namespace ace_button;

// WiFi credentials
char ssid[] = "SG";
char pass[] = "123456789";

// GPIO Pins
#define SensorPin       34   // Analog pin for moisture sensor
#define DHTPin          14   // DHT11
#define RelayPin        25
#define wifiLed         2
#define RelayButtonPin  32
#define BuzzerPin       26
#define Led             15   // Touch sensor LED

// DHT11 Type
#define DHTTYPE DHT11

// Blynk Virtual Pins
#define VPIN_TEMPERATURE V0
#define VPIN_HUMIDITY    V1
#define VPIN_MoistPer    V2
#define VPIN_BUTTON_1    V12

// Variables
int relay1State = LOW;
int pushButton1State = HIGH;
int sensorVal;
bool toggleRelay = LOW;
bool prevMode = true;
float temperature1 = 0;
float humidity1 = 0;

char auth[] = BLYNK_AUTH_TOKEN;

// Objects
ButtonConfig config1;
AceButton button1(&config1);
BlynkTimer timer;
DHT dht(DHTPin, DHTTYPE);

// Function to check Blynk status
void checkBlynkStatus() {
  if (!Blynk.connected()) {
    Serial.println("Blynk Not Connected");
    digitalWrite(wifiLed, LOW);
  } else {
    Serial.println("Blynk Connected");
    digitalWrite(wifiLed, HIGH);
  }
}

// BLYNK connected event
BLYNK_CONNECTED() {
  Blynk.syncVirtual(VPIN_MoistPer);
  Blynk.syncVirtual(VPIN_BUTTON_1);
  Blynk.syncVirtual(VPIN_TEMPERATURE);
  Blynk.syncVirtual(VPIN_HUMIDITY);
}

void setup() {
  Serial.begin(115200);

  // GPIO setup
  pinMode(RelayPin, OUTPUT);
  pinMode(wifiLed, OUTPUT);
  pinMode(Led, OUTPUT);
  pinMode(BuzzerPin, OUTPUT);
  pinMode(RelayButtonPin, INPUT_PULLUP);
  digitalWrite(wifiLed, LOW);
  digitalWrite(Led, LOW);
  digitalWrite(BuzzerPin, LOW);

  // Sensor and button init
  dht.begin();
  config1.setEventHandler(button1Handler);
  button1.init(RelayButtonPin);

  // WiFi & Blynk
  WiFi.begin(ssid, pass);
  Blynk.begin(auth, ssid, pass);

  // Timer tasks
  timer.setInterval(2000L, checkBlynkStatus);
  timer.setInterval(3000L, sendSensor);
  timer.setInterval(500L, checkPhysicalButton);
}

// Simple buzzer alert
void controlBuzzer(int duration) {
  digitalWrite(BuzzerPin, HIGH);
  delay(duration);
  digitalWrite(BuzzerPin, LOW);
}

// Read and send moisture sensor value
void getMoisture() {
  sensorVal = analogRead(SensorPin);
  int moisturePercent = map(sensorVal, 3000, 930, 0, 100);
  moisturePercent = constrain(moisturePercent, 0, 100);

  Serial.print("Soil Moisture: ");
  Serial.println(moisturePercent);

  Blynk.virtualWrite(VPIN_MoistPer, moisturePercent);
}

// Read and send temperature and humidity
void getWeather() {
  humidity1 = dht.readHumidity();
  temperature1 = dht.readTemperature();

  if (isnan(humidity1) || isnan(temperature1)) {
    Serial.println("DHT sensor failed!");
    return;
  }

  Serial.print("Temp: ");
  Serial.print(temperature1);
  Serial.print(" Humidity: ");
  Serial.println(humidity1);

  Blynk.virtualWrite(VPIN_TEMPERATURE, temperature1);
  Blynk.virtualWrite(VPIN_HUMIDITY, humidity1);
}

// Main sensor function
void sendSensor() {
  getWeather();
  getMoisture();
}

// Relay control logic based on soil moisture
void controlMoist() {
  int moisturePercent = map(sensorVal, 3000, 930, 0, 100);
  moisturePercent = constrain(moisturePercent, 0, 100);

  if (prevMode) {
    if (moisturePercent < 20 && !toggleRelay) {
      digitalWrite(RelayPin, HIGH);
      toggleRelay = true;
    } else if (moisturePercent > 45 && toggleRelay) {
      digitalWrite(RelayPin, LOW);
      toggleRelay = false;
    }
  }
}

// Manual button control
void checkPhysicalButton() {
  if (digitalRead(RelayButtonPin) == LOW) {
    if (pushButton1State != LOW) {
      relay1State = !relay1State;
      digitalWrite(RelayPin, relay1State);
      Blynk.virtualWrite(VPIN_BUTTON_1, relay1State);
    }
    pushButton1State = LOW;
  } else {
    pushButton1State = HIGH;
  }
}

// Main loop
void loop() {
  Blynk.run();
  timer.run();
  controlMoist();

  // Touch sensor + buzzer
  if (touchRead(T0) < 35) {
    digitalWrite(Led, HIGH);
    controlBuzzer(2000);
  } else {
    digitalWrite(Led, LOW);
  }
}

// Button release event
void button1Handler(AceButton* button, uint8_t eventType, uint8_t buttonState) {
  if (eventType == AceButton::kEventReleased) {
    digitalWrite(RelayPin, !digitalRead(RelayPin));
    toggleRelay = digitalRead(RelayPin);
    Blynk.virtualWrite(VPIN_BUTTON_1, toggleRelay);
  }
}

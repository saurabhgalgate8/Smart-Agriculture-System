#define BLYNK_TEMPLATE_ID "TMPL3XHIZAjOl"
#define BLYNK_TEMPLATE_NAME "smart agri"
#define BLYNK_AUTH_TOKEN "uSLuu6g7Bgbl2KWkaDk5rssMEBpDcyLs"  


char ssid[] = "SG"; //WiFi Name
char pass[] = "123456789"; //WiFi Password


int wetSoilVal = 930 ;  //min value when soil is wet
int drySoilVal = 3000 ;  //max value when soil is dry


int moistPerLow =   20 ;  //min moisture %
int moistPerHigh =  50 ;  //max moisture %

#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>  
#include <AceButton.h>
using namespace ace_button; 

// Define connections to sensor
#define SensorPin       34  //D34
#define DHTPin          14  //D14
#define RelayPin        25  //D25
#define wifiLed         2   //D2
#define RelayButtonPin  32  //D32
#define ModeSwitchPin   33  //D33
#define BuzzerPin       26  //D26
#define Led             15  //D15
// TOUCH SENSOR (TOUCH0) 4

#define DHTTYPE DHT11     // DHT 11

#define VPIN_TEMPERATURE V0
#define VPIN_HUMIDITY    V1
#define VPIN_MoistPer    V2 
#define VPIN_MODE_SWITCH V6
#define VPIN_RELAY       V12



int     sensorVal;
int     moisturePercentage;
bool    toggleRelay = LOW; //Define to remember the toggle state
bool    prevMode = true;
int     temperature1 = 0;
int     humidity1   = 0;
String  currMode  = "A";

char auth[] = BLYNK_AUTH_TOKEN;

ButtonConfig config1;
AceButton button1(&config1);
ButtonConfig config2;
AceButton button2(&config2);

void handleEvent1(AceButton*, uint8_t, uint8_t);
void handleEvent2(AceButton*, uint8_t, uint8_t);

BlynkTimer timer;
DHT dht(DHTPin, DHTTYPE);

void checkBlynkStatus() { // called every 3 seconds by SimpleTimer

  bool isconnected = Blynk.connected();
  if (isconnected == false) {
    Serial.print("Blynk Not Connected ");
    digitalWrite(wifiLed, LOW);
  }
  if (isconnected == true) {
    digitalWrite(wifiLed, HIGH);
    Serial.println("Blynk Connected");
  }
}

BLYNK_CONNECTED() {
  Blynk.syncVirtual(VPIN_MoistPer);
  Blynk.syncVirtual(VPIN_RELAY);
  Blynk.syncVirtual(VPIN_TEMPERATURE);
  Blynk.syncVirtual(VPIN_HUMIDITY);
  Blynk.virtualWrite(VPIN_MODE_SWITCH, prevMode);
}

BLYNK_WRITE(VPIN_RELAY) {
  if(!prevMode){
    toggleRelay = param.asInt();  // used to get value parameter from blynk
    digitalWrite(RelayPin, toggleRelay);
  }
  else{
    Blynk.virtualWrite(VPIN_RELAY, toggleRelay);
  }
}

BLYNK_WRITE(VPIN_MODE_SWITCH) {
  if(prevMode !=  param.asInt()){
    prevMode =  param.asInt();
    currMode = prevMode ? "A" : "M";
    // digitalWrite(ModeLed, prevMode);
    
    if(!prevMode && toggleRelay == HIGH){
      digitalWrite(RelayPin, LOW);
      toggleRelay = LOW;
      Blynk.virtualWrite(VPIN_RELAY, toggleRelay);
    }
   }   
}

LiquidCrystal_I2C lcd (0x27, 16,2);
void setup() {
  // Set up serial monitor
  Serial.begin(115200);
    lcd. begin();
  lcd. backlight();
  
  // Set pinmodes for GPIOs
  pinMode(RelayPin, OUTPUT);
  pinMode(wifiLed, OUTPUT);
  pinMode(Led, OUTPUT);
  pinMode(BuzzerPin, OUTPUT);
  pinMode(35, INPUT);

  pinMode(RelayButtonPin, INPUT_PULLUP);
  pinMode(ModeSwitchPin, INPUT_PULLUP);

  digitalWrite(wifiLed, LOW);
  digitalWrite(Led, LOW);
  digitalWrite(BuzzerPin, LOW);

  dht.begin();    // Enabling DHT sensor

  config1.setEventHandler(button1Handler);
  config2.setEventHandler(button2Handler);
  
  button1.init(RelayButtonPin);
  button2.init(ModeSwitchPin);

  lcd. setCursor(0, 0);
  lcd. print("  Initializing  ");
  for (int a = 5; a <= 10; a++) {
    lcd. setCursor(a, 1);
    lcd. print(".");
    delay(500);
  }
  lcd. clear();
  lcd. setCursor(11, 1);
  lcd. print("W:ON");
  
  delay(1000);  
  WiFi.begin(ssid, pass);
  timer.setInterval(2000L, checkBlynkStatus); // check if Blynk server is connected every 2 seconds
  timer.setInterval(3000L, sendSensor); // display and send sensor reading every 3 seconds
  Blynk.config(auth);
  //delay(1000);
  
 
}


void controlBuzzer(int duration){
  digitalWrite(BuzzerPin, HIGH);
  delay(duration);
  digitalWrite(BuzzerPin, LOW);
}



void getMoisture(){
  sensorVal = analogRead(SensorPin);

  // if (sensorVal > (wetSoilVal - 100) && sensorVal < (drySoilVal + 100) ){
   sensorVal = map(sensorVal, 0, 4095, 0, 100);
  sensorVal = (sensorVal - 100) * -1;
    // Print result to serial monitor
    Serial.print("Moisture Percentage: ");
    Serial.print(sensorVal);
    Serial.println(" %");
    //  Serial.println(sensorVal);
  delay(100);
  lcd. setCursor(0, 1);
  lcd. print("Soil:");
  lcd. print(sensorVal);
  lcd. print(" ");
  
  // else{
  //   Serial.println(sensorVal);
  // }
  delay(100);
}

void getWeather(){
  
  float h = dht.readHumidity();
  float t = dht.readTemperature(); // or dht.readTemperature(true) for Fahrenheit
  
  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }
  else {
    humidity1 = int(h);
    temperature1 = int(t);
     Serial.print("T:");
   Serial.println(temperature1);
    Serial.print("H:");
   Serial.println(humidity1);
  } 
   lcd. setCursor(0, 0);
  lcd. print("T:");
  lcd. print(t);

  lcd. setCursor(8, 0);
  lcd. print("H:");
  lcd. print(h);
}

void sendSensor()
{ 
  getMoisture(); // get Moisture reading
  getWeather(); // get reading from DHT11
  
  
  Blynk.virtualWrite(VPIN_MoistPer, sensorVal);
  Blynk.virtualWrite(VPIN_TEMPERATURE, temperature1);
  Blynk.virtualWrite(VPIN_HUMIDITY, humidity1);
}

void controlMoist(){
  if(prevMode){
    if (sensorVal < (moistPerLow)){
      if (toggleRelay == LOW){
        
        digitalWrite(RelayPin, HIGH);
        toggleRelay = HIGH;
        Blynk.virtualWrite(VPIN_RELAY, toggleRelay);
        delay(1000);
      }      
    }
    if (sensorVal > (moistPerHigh)){
      if (toggleRelay == HIGH){
        digitalWrite(RelayPin, LOW);
        toggleRelay = LOW;
        Blynk.virtualWrite(VPIN_RELAY, toggleRelay);
        delay(1000);
      } 
    } 
  }
  else{
    button1.check();
  }
}
 
 
 void loop() {

  if(touchRead(T0) < 35){
  digitalWrite(Led,HIGH);
  controlBuzzer(2000);
  }
else{
  digitalWrite(Led,LOW);
}

if(digitalRead(35)==HIGH){
 lcd. setCursor(11, 1);
 
   lcd. print("W:ON ");

}
else{
  lcd. setCursor(11, 1);

   lcd. print("W:OFF");

}

  Blynk.run();
  timer.run(); // Initiates SimpleTimer
  
  button2.check();
  controlMoist(); 
}

void button1Handler(AceButton* button, uint8_t eventType, uint8_t buttonState) {
  Serial.println("EVENT1");
  switch (eventType) {
    case AceButton::kEventReleased:
      //Serial.println("kEventReleased");
      digitalWrite(RelayPin, !digitalRead(RelayPin));
      toggleRelay = digitalRead(RelayPin);
      Blynk.virtualWrite(VPIN_RELAY, toggleRelay);
      break;
  }
}

void button2Handler(AceButton* button, uint8_t eventType, uint8_t buttonState) {
  Serial.println("EVENT2");
  switch (eventType) {
    case AceButton::kEventReleased:
      //Serial.println("kEventReleased");
      if(prevMode && toggleRelay == HIGH){
        digitalWrite(RelayPin, LOW);
        toggleRelay = LOW;
        Blynk.virtualWrite(VPIN_RELAY, toggleRelay);
      }
      prevMode = !prevMode;
      currMode = prevMode ? "A" : "M";
      Blynk.virtualWrite(VPIN_MODE_SWITCH, prevMode);
    
      break;
  }
}


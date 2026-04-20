#include <WiFi.h>
#include "ThingSpeak.h"


const char* ssid = "het";
const char* password = "Het1234@";


WiFiClient client;


unsigned long myChannelNumber = 3315323;
const char* myWriteAPIKey = "CX4UWRVRGDTNFT3L";


const int pulsePin = 34; // pulse sensor pin 
const int ledPin = 14;   // LED anode pin


int sensorValue = 0;
int heartRate = 0;
int alertStatus = 0;


// Function to blink LED  for 4 seconds
void blinkLEDFor4Seconds() {
  unsigned long startTime = millis();


  while (millis() - startTime < 4000) {
    digitalWrite(ledPin, HIGH);
    delay(150);
    digitalWrite(ledPin, LOW);
    delay(150);
  }
}


void setup() {
  Serial.begin(115200);
  delay(1000);


  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);


  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);


  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }


  Serial.println();
  Serial.println("WiFi connected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());


  ThingSpeak.begin(client);
}


void loop() {
  sensorValue = analogRead(pulsePin);


  
  heartRate = (sensorValue - 100) * 70 / (3000 - 100) + 60;


  // Alert logic
  if (heartRate > 120) {
    alertStatus = 1;
    Serial.println("ALERT: High Heart Rate!");
    blinkLEDFor4Seconds();
  } else {
    alertStatus = 0;
    digitalWrite(ledPin, LOW);
  }


  Serial.print("Sensor Value: ");
  Serial.print(sensorValue);
  Serial.print(" | Heart Rate: ");
  Serial.print(heartRate);
  Serial.print(" BPM | Alert: ");
  Serial.println(alertStatus);


  // Send data to ThingSpeak
  ThingSpeak.setField(1, heartRate);     
  ThingSpeak.setField(2, sensorValue);   
  ThingSpeak.setField(3, alertStatus);   


  int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);


  if (x == 200) {
    Serial.println("Data sent to ThingSpeak successfully.");
  } else {
    Serial.println("Data not sent.");
  }


  delay(20000);
}

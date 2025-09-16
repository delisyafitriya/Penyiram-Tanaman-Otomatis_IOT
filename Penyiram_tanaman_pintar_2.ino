#include <SimpleTimer.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <SPI.h>
#include <LiquidCrystal_I2C.h>
#include <I2CSoilMoistureSensor.h>

#define BLYNK_TEMPLATE_ID "TMPL67DWAkADN"
#define BLYNK_TEMPLATE_NAME "Smart Plant"
#define BLYNK_AUTH_TOKEN "hy-O1vLKzgxLgZraiTrkTNaOYmwAEbhY"

#define BLYNK_PRINT Serial

LiquidCrystal_I2C LCD(0x27, 16, 2);  // LCD board

int pump = 0;  // pin 0 on NodeMCU

char auth[] = "hy-O1vLKzgxLgZraiTrkTNaOYmwAEbhY"; // Blynk Auth Token
char ssid[] = "Ira Fams2";  // WiFi SSID
char pass[] = "irawadi9669";  // WiFi Password

SimpleTimer timer;
bool Relay = false;
bool manualMode = false;

void sendSensor() {  // Function to send sensor data to Blynk and control the LCD display
  int POT = analogRead(A0);
  Serial.print(POT);
  LCD.setCursor(0, 0);
  LCD.print("ADC");
  LCD.setCursor(4, 0);
  LCD.print(POT);
  LCD.print(" ");
  Blynk.virtualWrite(V0, POT);

  if (!manualMode) {  // Only perform automatic control if not in manual mode
    if (POT > 500) {
      Serial.println("KERING"); // Dry
      LCD.setCursor(9, 0);
      LCD.print("KERING");
      LCD.setCursor(5, 1);
      LCD.print("ON ");
      digitalWrite(pump, LOW);
      LCD.setCursor(0, 1);
      LCD.print("PUMP");

      for (int x = 0; x <= 10; x++) {
        LCD.setCursor(9, 1);
        LCD.print(x);
        delay(500);
      }
      digitalWrite(pump, HIGH);
      LCD.clear();
      LCD.setCursor(0, 0);
      LCD.print("AIR MERESAP");
      LCD.setCursor(0, 1);
      LCD.print("    WAIT");

      for (int x = 9; x > 0; x--) {
        LCD.setCursor(9, 1);
        LCD.print(x);
        delay(500);
      }
      LCD.clear();
    } else if (POT > 400 && POT <= 500) {
      Serial.println("NORMAL");
      LCD.setCursor(9, 0);
      LCD.print("NORMAL");
      LCD.setCursor(5, 1);
      LCD.print("OFF ");
      digitalWrite(pump, HIGH);
    } else if (POT <= 400) {
      Serial.println("BASAH");
      LCD.setCursor(9, 0);
      LCD.print("BASAH ");
      LCD.setCursor(5, 1);
      LCD.print("OFF ");
      digitalWrite(pump, HIGH);
    }
  }
}

BLYNK_WRITE(V1) {
  manualMode = param.asInt();
  if (manualMode) {
    Serial.println("Manual mode enabled");
  } else {
    Serial.println("Manual mode disabled");
  }
}

BLYNK_WRITE(V2) {
  Relay = param.asInt();
  if (Relay) {
    digitalWrite(pump, LOW);
    Serial.println("Pump manually turned on");
  } else {
    digitalWrite(pump, HIGH);
    Serial.println("Pump manually turned off");
  }
}

void setup() {
  Serial.begin(9600);
  Blynk.begin(auth, ssid, pass);
  timer.setInterval(1000L, sendSensor);
  LCD.clear();
  LCD.init();
  LCD.backlight();
  pinMode(pump, OUTPUT);
  digitalWrite(pump, HIGH);
}

void loop() {
  Blynk.run();
  timer.run();
  delay(100);
}

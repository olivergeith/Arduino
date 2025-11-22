#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>
#include "DHT.h"

/*
static const uint8_t D0 = 16;
static const uint8_t D1 = 5;
static const uint8_t D2 = 4;
static const uint8_t D3 = 0;
static const uint8_t D4 = 2;
static const uint8_t D5 = 14;
static const uint8_t D6 = 12;
static const uint8_t D7 = 13;
static const uint8_t D8 = 15;
static const uint8_t D9 = 3;
static const uint8_t D10 = 1;
*/

#define FAN_PIN 0     // == D3 The PWM pin connected to the fan speed control
#define DHT_PIN 4     // == D2 Digital pin connected to the DHT sensor
#define DHTTYPE DHT11 // DHT 11
DHT dht(DHT_PIN, DHTTYPE);

int fanSpeed = 0; // Variable to hold the fan speed value
float currentTemp = 0;

float einTemp = 27;
float ausTemp = 26;
boolean isRunning = false;


U8G2_SSD1306_128X64_NONAME_F_SW_I2C
u8g2(U8G2_R0, /* clock=*/ 12, /* data=*/ 14, /* reset=*/ U8X8_PIN_NONE);   // All Boards without Reset of the Display


void setup() {
  // put your setup code here, to run once:

  u8g2.begin();
  dht.begin();

  pinMode(FAN_PIN, OUTPUT);  // Set the fan pin as an output
  analogWrite(FAN_PIN, fanSpeed); // Set the fan to the initial speed
  Serial.begin(9600); // Initialize serial communication for control

}

void loop() {
  // put your main code here, to run repeatedly:
  readTemp();
// Check if data is available on the serial port
	if (Serial.available() > 0) {
		// Read the incoming command to change fan speed
		// Example: A number between 0 and 255
		int input = Serial.parseInt();
		Serial.print("Input speed : ");
		Serial.println(input);
		if (input != 0) {
			Serial.print("Input speed : ");
			Serial.println(input);
			fanSpeed = input;
		}

		// Constrain the value to the valid range
		fanSpeed = constrain(fanSpeed, 0, 255);

		// Print the new speed to the serial monitor
		Serial.print("Fan speed set to: ");
		Serial.println(fanSpeed);
		// Send the new PWM value to the fan
		analogWrite(FAN_PIN, fanSpeed);
	}

  
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_7x14B_tr);

  u8g2.drawStr(0,10,"FanSpeed = ");
  u8g2.setCursor(80,10);
  u8g2.print(fanSpeed);
 
  u8g2.drawStr(0,30,"Temp = ");
  u8g2.setCursor(80,30);
  u8g2.print(currentTemp);
 
  u8g2.sendBuffer();

  delay(1000);

}

void readTemp(){
	// Sensor readings may also be up to 2 seconds 'old' (its a very slow sensor)
	float h = dht.readHumidity();
	// Read temperature as Celsius (the default)
	float t = dht.readTemperature();

	Serial.print(F("Humidity: "));
	Serial.println(h);
	Serial.print(F("% Temperature: "));
	Serial.println(t);
	if (isnan(t)) {
		Serial.println(F("Failed to read from DHT sensor!"));
		return;
	}
	currentTemp = t;
}











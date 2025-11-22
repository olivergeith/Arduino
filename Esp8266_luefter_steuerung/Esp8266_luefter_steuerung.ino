#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>
#include "EEPROM.h"
#include "Adafruit_Debounce.h"
#include "DHT.h"

/*
static const uint8_t D0 = 16; PWM
static const uint8_t D1 = 5; PWM
static const uint8_t D2 = 4; PWM
static const uint8_t D3 = 0;
static const uint8_t D4 = 2;
static const uint8_t D5 = 14; DISPLAY
static const uint8_t D6 = 12; DISPLAY
static const uint8_t D7 = 13;
static const uint8_t D8 = 15;
static const uint8_t D9 = 3;
static const uint8_t D10 = 1;
*/

#define FAN_PIN 0      // == D3 The PWM pin connected to the fan speed control
#define DHT_PIN 4      // == D2 Digital pin connected to the DHT sensor
#define BUTTON_PIN 16  // == D0
#define FAN_MIN_SPEED 5
#define FAN_STARTUP_SPEED 40
#define TEMP_EIN 27
#define TEMP_AUS 26
#define DHTTYPE DHT11  // DHT 11

DHT dht(DHT_PIN, DHTTYPE);

int fanSpeed = 0;  // Variable to hold the fan speed value
int targetFanSpeed = 16;
float currentTemp = 0;
boolean isRunning = false;
boolean disc = true;
int millies = 0;
int deltaMillies = 5;


U8G2_SSD1306_128X64_NONAME_F_SW_I2C
u8g2(U8G2_R0, /* clock=*/12, /* data=*/14, /* reset=*/U8X8_PIN_NONE);  // All Boards without Reset of the Display

// Create a debounce object for the button, which will be pressed when LOW
Adafruit_Debounce button(BUTTON_PIN, LOW);

int address = 0;

void setup() {
	EEPROM.begin(16);

	u8g2.begin();
	dht.begin();

	pinMode(FAN_PIN, OUTPUT);        // Set the fan pin as an output
	analogWrite(FAN_PIN, fanSpeed);  // Set the fan to the initial speed
	Serial.begin(9600);              // Initialize serial communication for control

	// Initialize the button, which will set the pull-up as well!
	button.begin();
	targetFanSpeed = getStoredTargetFanSpeed();
}



void loop() {
	millies = millies + deltaMillies;
	if (millies > 500) {
		millies = 0;
	}
	// Update the button state, this will do the digitalRead() for us
	// must be called ~every 10ms to keep state and catch presses
	checkButton();

	// alle 500ms updates machen
	if (millies == 0) {
		float temp = readTemp();
		checkTemp(temp);
		checkFanSpeed();
		updateDisplay();
		analogWrite(FAN_PIN, fanSpeed);
	}

	delay(deltaMillies);
}

void checkButton() {
	button.update();
	if (button.justPressed()) {
		Serial.println("Button was just pressed!");
		targetFanSpeed = targetFanSpeed + 1;
		if (targetFanSpeed > 20) {
			targetFanSpeed = FAN_MIN_SPEED;
		}
		storeTargetFanSpeed();
	}
}

void updateDisplay() {
	u8g2.clearBuffer();
	u8g2.setFont(u8g2_font_7x14B_tr);

	u8g2.drawStr(0, 10, "Fan: ");
	u8g2.setCursor(30, 10);
	u8g2.print(fanSpeed);

	u8g2.drawFrame(2, 12, 3 * FAN_STARTUP_SPEED + 2, 10);
	u8g2.drawBox(3, 13, 3 * fanSpeed + 1, 3);
	u8g2.drawBox(3, 17, 3 * targetFanSpeed + 1, 4);
	u8g2.setCursor(3 + 3 * targetFanSpeed, 35);
	u8g2.print(targetFanSpeed);


	//u8g2.drawStr(0, 60, "Temp: ");
	u8g2.setCursor(100, 10);
	u8g2.print((int)currentTemp);
	u8g2.drawStr(118, 10, "C");

	// Ventilator image
	if (isRunning) {
		disc = !disc;
	}
	int xPos = 110;
	int yPos = 45;
	u8g2.drawCircle(xPos, yPos, 12);
	if (disc) {
		u8g2.drawDisc(xPos, yPos, 11, U8G2_DRAW_UPPER_RIGHT);
		u8g2.drawDisc(xPos, yPos, 11, U8G2_DRAW_LOWER_LEFT);
	} else {
		u8g2.drawDisc(xPos, yPos, 11, U8G2_DRAW_UPPER_LEFT);
		u8g2.drawDisc(xPos, yPos, 11, U8G2_DRAW_LOWER_RIGHT);
	}

	u8g2.sendBuffer();
}


float readTemp() {

	// Read temperature as Celsius (the default)
	float t = dht.readTemperature();

	//	Serial.print(F("Temperature: "));
	//	Serial.println(t);
	if (isnan(t)) {
		Serial.println(F("Failed to read from DHT sensor!"));
		return currentTemp;
	}
	return t;
}

void checkTemp(float temp) {
	float delta = temp - currentTemp;
	if (delta > 0.5 || delta < 0.5) {
		currentTemp = temp;
	}

	if (isRunning) {
		if (currentTemp < TEMP_AUS) {
			isRunning = false;
			fanSpeed = 0;
		}
	} else {
		if (currentTemp >= TEMP_EIN) {
			isRunning = true;
			fanSpeed = FAN_STARTUP_SPEED;
		}
	}
}

void checkFanSpeed() {
	if (isRunning) {
		if (fanSpeed > targetFanSpeed) {
			fanSpeed = fanSpeed - 1;
		} else {
			fanSpeed = targetFanSpeed;
		}
	}
}
int getStoredTargetFanSpeed() {
	byte high = EEPROM.read(0);  //read the first half
	byte low = EEPROM.read(1);   //read the second half
	return (high << 8) + low;    //reconstruct the integer
}

void storeTargetFanSpeed() {
	EEPROM.write(0, highByte(targetFanSpeed));  //write the first half
	EEPROM.write(1, lowByte(targetFanSpeed));   //write the second half
	EEPROM.commit();
}

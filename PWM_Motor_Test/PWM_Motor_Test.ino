#define FAN_PIN 3     // The PWM pin connected to the fan speed control


int fanSpeed = 25;  // Variable to hold the fan speed value


void setup() {
	pinMode(FAN_PIN, OUTPUT);  // Set the fan pin as an output
	analogWrite(FAN_PIN, fanSpeed);  // Set the fan to the initial speed
	Serial.begin(9600);              // Initialize serial communication for control
}

void loop() {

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
  		// Constrain the value to the valid range
	  	fanSpeed = constrain(fanSpeed, 0, 255);
		}


		// Print the new speed to the serial monitor
		Serial.print("Fan speed set to: ");
		Serial.println(fanSpeed);
		// Send the new PWM value to the fan
		analogWrite(FAN_PIN, fanSpeed);
	}
}

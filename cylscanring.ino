#include <Wire.h>
#include "Adafruit_VL6180X.h"
#include <SoftwareSerial.h>

#define LASER_PIN A4

#define BEEP_PIN 12
#define LED1_PIN 5  // red
#define LED2_PIN 6  // blue

#define STARTDIST 100  // How close detected object should be
                       // to trigger start or lost object

byte scanstage = 0;
unsigned long scantime;

Adafruit_VL6180X vl = Adafruit_VL6180X();

#define SWSER
#ifdef SWSER
SoftwareSerial mySerial(10, LED2_PIN);  // RX, TX
#endif

void beepms(int duration) {
	pinMode(BEEP_PIN, OUTPUT);
	digitalWrite(BEEP_PIN, LOW);
	delay(duration);
	digitalWrite(BEEP_PIN, HIGH);
	pinMode(BEEP_PIN, INPUT);
}

void setup() {
	pinMode(LASER_PIN, OUTPUT);
	pinMode(LED1_PIN, OUTPUT);
	pinMode(LED2_PIN, OUTPUT);
	digitalWrite(LED1_PIN, LOW);
	if (!vl.begin()) {
		while (1)
			;
	}
	digitalWrite(LED2_PIN, LOW);
	delay(500);
	digitalWrite(LED1_PIN, HIGH);
	digitalWrite(LED2_PIN, HIGH);
	digitalWrite(LASER_PIN, HIGH);
	beepms(300);
	digitalWrite(LASER_PIN, LOW);
#ifdef SWSER
  mySerial.begin(300);
	mySerial.write(255);
	mySerial.write(240);
	mySerial.write(240);
#endif
}

void loop() {
	uint8_t range = vl.readRange();
	uint8_t status = vl.readRangeStatus();
	if (status == VL6180X_ERROR_NONE) {
		digitalWrite(LED1_PIN, HIGH);
		if (range < STARTDIST) digitalWrite(LED2_PIN, LOW);
		else digitalWrite(LED2_PIN, HIGH);
	} else digitalWrite(LED1_PIN, LOW);

	if ((status == VL6180X_ERROR_NONE) && (range < STARTDIST)) {
		if (scanstage == 0) {
			// begin scan
			scantime = millis();
			digitalWrite(LASER_PIN, HIGH);
			scanstage++;
			beepms(100);
			delay(50);
		}
	} else if (scanstage > 0) {  // lost track
		digitalWrite(LASER_PIN, LOW);
#ifdef SWSER
		mySerial.write(255);
		mySerial.write(255);
		mySerial.write(255);
#endif
		delay(100);
		scanstage = 0;
		beepms(100);
		delay(100);
		beepms(100);
	}
	if ((scanstage > 0) && ((millis() - scantime) > 1000)) {
		digitalWrite(LASER_PIN, LOW);
	}
#ifdef SWSER
	if (scanstage) mySerial.write(range);
#endif
}

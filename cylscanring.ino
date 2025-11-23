#include <Wire.h>
#include "Adafruit_VL6180X.h"
#include <SoftwareSerial.h>
#include <EEPROM.h>

#include "Adafruit_BLE.h"
#include "Adafruit_BluefruitLE_SPI.h"
#include "Adafruit_BluefruitLE_UART.h"

#include "BluefruitConfig.h"

#define LASER_PIN A4

#define BEEP_PIN 12
#define LED1_PIN 5  // red
#define LED2_PIN 6  // blue

#define STARTDIST 100  // How close detected object should be
                       // to trigger start or lost object

#define  MAGIC           42  /* To detect if flash has been initialized */

byte scanstage = 0;
unsigned long scantime;

Adafruit_VL6180X vl = Adafruit_VL6180X();

Adafruit_BluefruitLE_SPI ble(BLUEFRUIT_SPI_CS, BLUEFRUIT_SPI_IRQ, BLUEFRUIT_SPI_RST);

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
	digitalWrite(LED1_PIN, HIGH);
	digitalWrite(LED2_PIN, LOW);
	int adx = 0;
	uint16_t val = (EEPROM.read(adx) << 8) + EEPROM.read(adx + 1);
	ble.begin(0);
	if (val != MAGIC) {
		EEPROM.update(adx, MAGIC >> 8); EEPROM.update(adx + 1, MAGIC);
		ble.factoryReset();
		ble.sendCommandCheckOK("AT+GAPDEVNAME=limbscanner-ring");
		ble.sendCommandCheckOK("AT+HWMODELED=DISABLE");
	}
	ble.echo(false);
	ble.sendCommandCheckOK("AT+BleHIDEn=On");
	ble.sendCommandCheckOK("AT+BleKeyboardEn=On");
	ble.sendCommandCheckOK("AT+GAPCONNECTABLE=1");
	ble.sendCommandCheckOK("AT+GAPSTARTADV");
	//ble.sendCommandCheckOK("AT+BLEKEYBOARDCODE=00-00");
	ble.reset();
	delay(500);
	digitalWrite(LED2_PIN, HIGH);
	digitalWrite(LASER_PIN, HIGH);
	beepms(300);
	digitalWrite(LASER_PIN, LOW);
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
			ble.println("AT+BleKeyboard=A");
			ble.waitForOK();
			beepms(100);
			delay(50);
		}
	} else if (scanstage > 0) {  // lost track
		digitalWrite(LASER_PIN, LOW);
		delay(100);
		ble.println("AT+BleKeyboard=Z");
		ble.waitForOK();
		scanstage = 0;
		beepms(100);
		delay(100);	
		beepms(100);
	}
	if ((scanstage > 0) && ((millis() - scantime) > 6000)) {
		digitalWrite(LASER_PIN, LOW);
	}
	if (scanstage) {
		ble.print("AT+BleKeyboard=");
		ble.print(range);
		ble.println(" ");
		ble.waitForOK();
	}
}

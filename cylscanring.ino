#define LASER_PIN A4

#define BEEP_PIN 12
#define LED1_PIN 5
#define LED2_PIN 6

void setup()
{  
    pinMode(LASER_PIN, OUTPUT);
    pinMode(BEEP_PIN, OUTPUT);
    pinMode(LED1_PIN, OUTPUT);
    pinMode(LED2_PIN, OUTPUT);
    digitalWrite(BEEP_PIN, LOW);
    digitalWrite(LED1_PIN, LOW);
    digitalWrite(LED2_PIN, LOW);
    delay(500);
    digitalWrite(BEEP_PIN, HIGH);
    digitalWrite(LED1_PIN, HIGH);
    digitalWrite(LED2_PIN, HIGH);
    pinMode(BEEP_PIN, INPUT);

    Serial.begin(115200);

}

void loop()
{
    if (Serial.available() > 0) {
        switch (Serial.read()) {
            case 'a':
                digitalWrite(LASER_PIN, HIGH);
                delay(500);
                digitalWrite(LASER_PIN, LOW);
                break;
            case 'b':
                pinMode(BEEP_PIN, OUTPUT);
                digitalWrite(BEEP_PIN, LOW);
                delay(500);
                digitalWrite(BEEP_PIN, HIGH);
                pinMode(BEEP_PIN, INPUT);
                break;
            case 'c':
                digitalWrite(LED1_PIN, LOW);
                delay(500);
                digitalWrite(LED1_PIN, HIGH);
                break;
            case 'd':
                digitalWrite(LED2_PIN, LOW);
                delay(500);
                digitalWrite(LED2_PIN, HIGH);
                break;
        }
    }
}

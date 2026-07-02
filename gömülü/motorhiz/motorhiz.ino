#define increaseButton 2
#define decreaseButton 3
#define motorPin 9
#define greenLed 12
#define redLed 13

int motorSpeed = 0;
int stepValue = 25;

int increaseState;
int decreaseState;

void setup() {
  Serial.begin(9600);

  pinMode(increaseButton, INPUT);
  pinMode(decreaseButton, INPUT);

  pinMode(motorPin, OUTPUT);

  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);

  analogWrite(motorPin, motorSpeed);

  Serial.println("DC Motor Hiz Kontrol Sistemi Basladi");
  Serial.println("-----------------------------------");
}

void loop() {
  increaseState = digitalRead(increaseButton);
  decreaseState = digitalRead(decreaseButton);

  if (increaseState == HIGH) {
    motorSpeed = motorSpeed + stepValue;

    if (motorSpeed > 255) {
      motorSpeed = 255;
    }

    analogWrite(motorPin, motorSpeed);

    digitalWrite(greenLed, HIGH);
    digitalWrite(redLed, LOW);

    Serial.print("Motor hizi artti. PWM: ");
    Serial.println(motorSpeed);

    delay(250);
  }

  if (decreaseState == HIGH) {
    motorSpeed = motorSpeed - stepValue;

    if (motorSpeed < 0) {
      motorSpeed = 0;
    }

    analogWrite(motorPin, motorSpeed);

    digitalWrite(greenLed, LOW);
    digitalWrite(redLed, HIGH);

    Serial.print("Motor hizi azaldi. PWM: ");
    Serial.println(motorSpeed);

    delay(250);
  }
}

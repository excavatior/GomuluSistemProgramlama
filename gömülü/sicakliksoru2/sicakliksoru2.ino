#define lm35 A0
#define isiticiled 3
#define fan 5
#define alarmled 8

float voltage, celsius;
int lm35degeri;

void setup() {
Serial.begin(9600);
pinMode(isiticiled, OUTPUT);
pinMode(fan, OUTPUT);
pinMode(alarmled, OUTPUT);
}


void loop() {
  Sicaklik();
  Kontrol();
  Terminal();
  delay(2000);
}
void Sicaklik(){
  lm35degeri=analogRead(lm35);
  voltage=(lm35degeri*5.0)/1023.0;
  celsius=voltage*100;
}
void Kontrol(){
   if (celsius < 20) {
    digitalWrite(isiticiled, HIGH);
  }
  else {
    digitalWrite(isiticiled, LOW);
  }

  if (celsius > 30) {
    digitalWrite(fan, HIGH);
  }
  else {
    digitalWrite(fan, LOW);
  }

  if (celsius > 35) {
    digitalWrite(alarmled, HIGH);
  }
  else {
    digitalWrite(alarmled, LOW);
  }
}
void Terminal(){
  if(digitalRead(isiticiled)== LOW) Serial.println("Isitici kapali");
  else Serial.println("Isitici acik");
  if(digitalRead(fan)== LOW) Serial.println("fan kapali");
  else Serial.println("fan acik");
  if(digitalRead(alarmled)== LOW) Serial.println("alarmled kapali");
  else Serial.println("alarmled acik");
  Serial.print("Sicaklik degeri: ");
  Serial.println(celsius);
}

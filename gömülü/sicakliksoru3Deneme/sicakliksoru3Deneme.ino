#define pt100 A0
#define fan 5
#define alarmled 8
#define isiticiled 3

int sensordegeri;
float sicaklik, gerilim, pt100direnc;

void setup() {
  Serial.begin(9600);
  pinMode(alarmled, OUTPUT);
  pinMode(isiticiled, OUTPUT);
  pinMode(fan, OUTPUT);
}

void loop() {
  Sicaklikhesapla();
  Kontrol();
  Terminal();
  delay(2000);
}
void Sicaklikhesapla(){
  sensordegeri=analogRead(pt100);
  gerilim=sensordegeri*5.0/1023.0;
  pt100direnc=gerilim*100.0/(5.0-gerilim);
  sicaklik=(pt100direnc-100.0)/0.392;
}
void Kontrol(){
  if(sicaklik < 25) digitalWrite(isiticiled, HIGH);
  else digitalWrite(isiticiled, LOW);
  if(sicaklik > 30) digitalWrite(fan, HIGH);
  else digitalWrite(fan, LOW);
  if(sicaklik > 35) digitalWrite(alarmled, HIGH);
  else digitalWrite(alarmled, LOW); 
}
void Terminal(){
  Serial.print("Sicaklik Degeri: ");
  Serial.print(sicaklik);
  if(digitalRead(isiticiled)== HIGH) Serial.print(" Isitici Acik  ");
  else Serial.print(" Isitici Kapali  ");
  if(digitalRead(fan)== HIGH) Serial.print("fan acik  ");
  else Serial.print("fan kapali  ");
  if(digitalRead(alarmled)== HIGH) Serial.println("Alarm Acik");
  else Serial.println("Alarm Kapali");
}

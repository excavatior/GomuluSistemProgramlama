#define lm35Pin A0
#define resetButon 2
#define isiticiLed 3
#define fanMotor 5
#define fanLed 6
#define buzzerPin 7
#define alarmLed 8

int adcDegeri;
float gerilim, sicaklik;

bool isiticiAcik = false;
bool fanAcik = false;
bool alarmAcik = false;

void setup() {
  Serial.begin(9600);

  pinMode(resetButon, INPUT);

  pinMode(isiticiLed, OUTPUT);
  pinMode(fanMotor, OUTPUT);
  pinMode(fanLed, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(alarmLed, OUTPUT);
  Serial.println("Akilli Tavuk Kumesi Sicaklik Kontrol Sistemi");
  Serial.println("--------------------------------------------");
}

void loop() {
  sicaklikOku();

  isiticiKontrol();
  fanKontrol();
  alarmKontrol();

  cikislariGuncelle();

  terminaleYaz();

  delay(2000);
}

void sicaklikOku() {
  adcDegeri = analogRead(lm35Pin);

  gerilim = adcDegeri * 5.0 / 1023.0;

  sicaklik = gerilim * 100.0;
}

void isiticiKontrol() {
  if (sicaklik < 24.0) {
    isiticiAcik = true;
  }

  if (sicaklik > 28.0) {
    isiticiAcik = false;
  }
}

void fanKontrol() {
  if (sicaklik > 32.0) {
    fanAcik = true;
  }

  if (sicaklik < 29.0) {
    fanAcik = false;
  }
}

void alarmKontrol() {
  if (sicaklik > 35.0) {
    alarmAcik = true;
  }

  if (digitalRead(resetButon) == HIGH) {
    if (sicaklik < 35.0) {
      alarmAcik = false;
    }
  }
}

void cikislariGuncelle() {
  if (isiticiAcik == true) {
    digitalWrite(isiticiLed, HIGH);
  }
  else {
    digitalWrite(isiticiLed, LOW);
  }

  if (fanAcik == true) {
    digitalWrite(fanMotor, HIGH);
    digitalWrite(fanLed, HIGH);
  }
  else {
    digitalWrite(fanMotor, LOW);
    digitalWrite(fanLed, LOW);
  }

  if (alarmAcik == true) {
    digitalWrite(alarmLed, HIGH);
    tone(buzzerPin, 1000);
  }
  else {
    digitalWrite(alarmLed, LOW);
    noTone(buzzerPin);
  }
}

void terminaleYaz() {
  Serial.print("Sicaklik: ");
  Serial.print(sicaklik, 1);
  Serial.print(" C");

  Serial.print("  Isitici: ");
  if (isiticiAcik == true) {
    Serial.print("ACIK");
  }
  else {
    Serial.print("KAPALI");
  }

  Serial.print("  Fan: ");
  if (fanAcik == true) {
    Serial.print("ACIK");
  }
  else {
    Serial.print("KAPALI");
  }

  Serial.print("  Alarm: ");
  if (alarmAcik == true) {
    Serial.println("ACIK");
  }
  else {
    Serial.println("KAPALI");
  }

  Serial.println("--------------------------------------------");
}

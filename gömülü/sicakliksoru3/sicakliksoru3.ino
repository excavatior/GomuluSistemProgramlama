#define pt100Pin A0
#define isiticiLed 3
#define fan 5
#define alarmLed 8

int adcDegeri;
float gerilim;
float ptDirenc;
float sicaklik;

void setup() {
  Serial.begin(9600);

  pinMode(isiticiLed, OUTPUT);
  pinMode(fan, OUTPUT);
  pinMode(alarmLed, OUTPUT);

  Serial.println("PT100 Sicaklik Kontrol Sistemi");
  Serial.println("------------------------------");
}

void loop() {
  SicaklikOku();
  KontrolEt();
  TerminaleYaz();

  delay(2000);
}

void SicaklikOku() {
  adcDegeri = analogRead(pt100Pin);

  gerilim = adcDegeri * 5.0 / 1023.0;

  ptDirenc = 100.0 * gerilim / (5.0 - gerilim);

  sicaklik = (ptDirenc - 100.0) / 0.392;
}

void KontrolEt() {
  if (sicaklik < 20) {
    digitalWrite(isiticiLed, HIGH);
  }
  else {
    digitalWrite(isiticiLed, LOW);
  }

  if (sicaklik > 30) {
    digitalWrite(fan, HIGH);
  }
  else {
    digitalWrite(fan, LOW);
  }

  if (sicaklik > 35) {
    digitalWrite(alarmLed, HIGH);
  }
  else {
    digitalWrite(alarmLed, LOW);
  }
}

void TerminaleYaz() {
  Serial.print("ADC: ");
  Serial.print(adcDegeri);

  Serial.print("  Gerilim: ");
  Serial.print(gerilim, 3);
  Serial.print(" V");

  Serial.print("  Direnc: ");
  Serial.print(ptDirenc, 2);
  Serial.print(" ohm");

  Serial.print("  Sicaklik: ");
  Serial.print(sicaklik, 1);
  Serial.println(" C");

  if (digitalRead(isiticiLed) == HIGH) {
    Serial.println("Isitici: ACIK");
  }
  else {
    Serial.println("Isitici: KAPALI");
  }

  if (digitalRead(fan) == HIGH) {
    Serial.println("Fan: ACIK");
  }
  else {
    Serial.println("Fan: KAPALI");
  }

  if (digitalRead(alarmLed) == HIGH) {
    Serial.println("Alarm: ACIK");
  }
  else {
    Serial.println("Alarm: KAPALI");
  }

  Serial.println("------------------------------");
}

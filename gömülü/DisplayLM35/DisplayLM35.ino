#define lm35Pin A0

#define display1 9
#define display2 10

#define ledKirmizi 11
#define ledMavi 12
#define ledYesil 13

int segmentPinleri[7] = {2, 3, 4, 5, 6, 7, 8};

// Siralama: a, b, c, d, e, f, g
// Common cathode icin:
// 1 = segment yanar
// 0 = segment soner
byte rakamlar[10][7] = {
  {1, 1, 1, 1, 1, 1, 0}, // 0
  {0, 1, 1, 0, 0, 0, 0}, // 1
  {1, 1, 0, 1, 1, 0, 1}, // 2
  {1, 1, 1, 1, 0, 0, 1}, // 3
  {0, 1, 1, 0, 0, 1, 1}, // 4
  {1, 0, 1, 1, 0, 1, 1}, // 5
  {1, 0, 1, 1, 1, 1, 1}, // 6
  {1, 1, 1, 0, 0, 0, 0}, // 7
  {1, 1, 1, 1, 1, 1, 1}, // 8
  {1, 1, 1, 1, 0, 1, 1}  // 9
};

int adcDegeri;
float gerilim;
float celsius;

int sicaklikTam;
int onlarBasamagi;
int birlerBasamagi;

void setup() {
  Serial.begin(9600);

  for (int i = 0; i < 7; i++) {
    pinMode(segmentPinleri[i], OUTPUT);
  }

  pinMode(display1, OUTPUT);
  pinMode(display2, OUTPUT);

  pinMode(ledKirmizi, OUTPUT);
  pinMode(ledMavi, OUTPUT);
  pinMode(ledYesil, OUTPUT);

  digitalWrite(display1, HIGH);
  digitalWrite(display2, HIGH);
}

void loop() {
  SicaklikOku();
  LedKontrol();
  TerminaleYaz();

  // Yaklasik 2 saniye boyunca displayi surekli yenile
  for (int i = 0; i < 200; i++) {
    DisplayGoster();
  }
}

void SicaklikOku() {
  adcDegeri = analogRead(lm35Pin);

  gerilim = adcDegeri * 5.0 / 1023.0;

  celsius = gerilim * 100.0;

  sicaklikTam = int(celsius + 0.5);

  if (sicaklikTam < 0) {
    sicaklikTam = 0;
  }

  if (sicaklikTam > 99) {
    sicaklikTam = 99;
  }

  onlarBasamagi = sicaklikTam / 10;
  birlerBasamagi = sicaklikTam % 10;
}

void LedKontrol() {
  if (celsius > 30) {
    digitalWrite(ledKirmizi, HIGH);
    digitalWrite(ledMavi, LOW);
    digitalWrite(ledYesil, LOW);
  }
  else if (celsius < 20) {
    digitalWrite(ledKirmizi, LOW);
    digitalWrite(ledMavi, HIGH);
    digitalWrite(ledYesil, LOW);
  }
  else {
    digitalWrite(ledKirmizi, LOW);
    digitalWrite(ledMavi, LOW);
    digitalWrite(ledYesil, HIGH);
  }
}

void DisplayGoster() {
  // Iki displayi de once kapat
  digitalWrite(display1, HIGH);
  digitalWrite(display2, HIGH);

  // Onlar basamagini sol displayde goster
  RakamYaz(onlarBasamagi);
  digitalWrite(display1, LOW);
  delay(5);
  digitalWrite(display1, HIGH);

  // Birler basamagini sag displayde goster
  RakamYaz(birlerBasamagi);
  digitalWrite(display2, LOW);
  delay(5);
  digitalWrite(display2, HIGH);
}

void RakamYaz(int rakam) {
  for (int i = 0; i < 7; i++) {
    digitalWrite(segmentPinleri[i], rakamlar[rakam][i]);
  }
}

void TerminaleYaz() {
  Serial.print("ADC: ");
  Serial.print(adcDegeri);

  Serial.print("  Gerilim: ");
  Serial.print(gerilim, 3);
  Serial.print(" V");

  Serial.print("  Sicaklik: ");
  Serial.print(celsius, 1);
  Serial.println(" C");

  if (digitalRead(ledKirmizi) == HIGH) {
    Serial.println("Durum: SICAKLIK YUKSEK");
  }
  else if (digitalRead(ledMavi) == HIGH) {
    Serial.println("Durum: SICAKLIK DUSUK");
  }
  else {
    Serial.println("Durum: SICAKLIK NORMAL");
  }

  Serial.println("----------------------------------");
}

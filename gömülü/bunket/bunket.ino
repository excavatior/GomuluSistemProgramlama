#define loadcellPin A0
#define limitSwitch 2

#define secim100 3
#define secim250 4
#define secim500 5

#define girisVana 8
#define cikisVana 9
#define bantMotoru 10

int adcDegeri;
float gerilim;
float agirlikKg;

bool girisVanaAcik = false;

void setup() {
  Serial.begin(9600);

  pinMode(limitSwitch, INPUT);

  pinMode(secim100, INPUT);
  pinMode(secim250, INPUT);
  pinMode(secim500, INPUT);

  pinMode(girisVana, OUTPUT);
  pinMode(cikisVana, OUTPUT);
  pinMode(bantMotoru, OUTPUT);

  digitalWrite(girisVana, LOW);
  digitalWrite(cikisVana, LOW);
  digitalWrite(bantMotoru, HIGH);
}

void loop() {
  AgirlikOku();

  GirisVanaKontrol();

  int paketGram = PaketSec();

  TerminaleYaz(paketGram);

  if (digitalRead(limitSwitch) == HIGH) {
    Serial.println("Paket dolum noktasina geldi.");

    digitalWrite(bantMotoru, LOW);

    if (paketGram == 0) {
      Serial.println("Paket secimi yapilmadi. Dolum yok.");
      digitalWrite(bantMotoru, HIGH);
    }
    else if (agirlikKg < paketGram / 1000.0) {
      Serial.println("Bunkerde yeterli baharat yok.");
      digitalWrite(bantMotoru, HIGH);
    }
    else {
      PaketDoldur(paketGram);
    }

    while (digitalRead(limitSwitch) == HIGH) {
      // limit switch birakilana kadar bekle
    }

    delay(300);
  }
  else {
    digitalWrite(bantMotoru, HIGH);
  }

  delay(1000);
}

void AgirlikOku() {
  adcDegeri = analogRead(loadcellPin);

  gerilim = adcDegeri * 5.0 / 1023.0;

  // Loadcell 100mV/kg:
  // 1V = 10kg
  agirlikKg = gerilim * 10.0;
}

void GirisVanaKontrol() {
  if (agirlikKg < 5.0) {
    girisVanaAcik = true;
  }

  if (agirlikKg > 45.0) {
    girisVanaAcik = false;
  }

  if (girisVanaAcik == true) {
    digitalWrite(girisVana, HIGH);
  }
  else {
    digitalWrite(girisVana, LOW);
  }
}

int PaketSec() {
  if (digitalRead(secim500) == HIGH) {
    return 500;
  }
  else if (digitalRead(secim250) == HIGH) {
    return 250;
  }
  else if (digitalRead(secim100) == HIGH) {
    return 100;
  }
  else {
    return 0;
  }
}

void PaketDoldur(int paketGram) {
  unsigned long dolumSuresiMs;

  dolumSuresiMs = (paketGram / 50) * 1000UL;

  Serial.print("Dolum basladi. Paket: ");
  Serial.print(paketGram);
  Serial.print(" g  Sure: ");
  Serial.print(dolumSuresiMs / 1000);
  Serial.println(" saniye");

  digitalWrite(cikisVana, HIGH);

  delay(dolumSuresiMs);

  digitalWrite(cikisVana, LOW);

  Serial.println("Dolum tamamlandi.");

  digitalWrite(bantMotoru, HIGH);

  Serial.println("Bant motoru tekrar calisti.");
  Serial.println("---------------------------------");
}

void TerminaleYaz(int paketGram) {
  Serial.print("ADC: ");
  Serial.print(adcDegeri);

  Serial.print("  Gerilim: ");
  Serial.print(gerilim, 2);
  Serial.print(" V");

  Serial.print("  Agirlik: ");
  Serial.print(agirlikKg, 1);
  Serial.print(" kg");

  Serial.print("  Secilen paket: ");
  Serial.print(paketGram);
  Serial.println(" g");

  if (digitalRead(girisVana) == HIGH) {
    Serial.println("Ust giris vanasi: ACIK");
  }
  else {
    Serial.println("Ust giris vanasi: KAPALI");
  }

  if (digitalRead(cikisVana) == HIGH) {
    Serial.println("Alt cikis vanasi: ACIK");
  }
  else {
    Serial.println("Alt cikis vanasi: KAPALI");
  }

  if (digitalRead(bantMotoru) == HIGH) {
    Serial.println("Bant motoru: CALISIYOR");
  }
  else {
    Serial.println("Bant motoru: DURDU");
  }
}

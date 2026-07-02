#define fotosel1 2
#define fotosel2 3

float mesafe = 10.0;      // iki fotosel arasi mesafe, metre
float hizLimiti = 90.0;   // km/h

unsigned long baslangicZamani;
unsigned long bitisZamani;
unsigned long gecenSure;

float sure;
float hiz;

void setup() {
  Serial.begin(9600);

  pinMode(fotosel1, INPUT);
  pinMode(fotosel2, INPUT);

  Serial.println("Radar Sistemi Basladi");
  Serial.println("---------------------");
  Serial.println("Fotosel mantigi: Engel yok = 1, Engel var = 0");
}

void loop() {
  // 1. fotosel kesilirse, yani D2 LOW olursa
  if (digitalRead(fotosel1) == LOW) {
    baslangicZamani = micros();

    Serial.println("1. fotosel kesildi. Zaman basladi.");

    // 1. fotosel tekrar normale donene kadar bekle
    while (digitalRead(fotosel1) == LOW) {
      // bekle
    }

    Serial.println("2. fotosel bekleniyor...");
     
    // 2. fotosel kesilene kadar bekle
    while(digitalRead(fotosel2)==HIGH);
    while(digitalRead(fotosel2)==LOW);
    bitisZamani = micros();

    gecenSure = bitisZamani - baslangicZamani;

    sure = gecenSure / 1000000.0;

    hiz = (mesafe / sure) * 3.6;

    Serial.print("Sure: ");
    Serial.print(sure, 3);
    Serial.println(" saniye");

    Serial.print("Hiz: ");
    Serial.print(hiz, 1);
    Serial.println(" km/h");

    if (hiz > hizLimiti) {
      Serial.println("Durum: HIZ LIMITI ASILDI");
    }
    else {
      Serial.println("Durum: HIZ NORMAL");
    }

    Serial.println("---------------------");
    
    delay(500);
  }
}

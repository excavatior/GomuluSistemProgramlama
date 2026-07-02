float sinVal;
int toneVal;

void setup() {
  pinMode(8, OUTPUT);
}

void loop() {
  for (int x = 0; x < 180; x++) {
    // dereceyi radyana cevir ve sinus degerini al
    sinVal = sin(x * (3.1412 / 180));

    // sinus degerinden frekans uret
    toneVal = 2000 + int(sinVal * 1000);

    // piezo buzzer'a sesi gonder
    tone(8, toneVal);

    delay(2);
  }
}

#define fotosel1 2
#define fotosel2 3

float mesafe=10.0;
unsigned long baslangiczaman;
unsigned long bitiszaman;
float sureSaniye;
float hiz;

void setup() {
  Serial.begin(9600);
  pinMode(fotosel1, INPUT);
  pinMode(fotosel2, INPUT);
  Serial.println("Olcum basliyor");
}

void loop() {
  if(digitalRead(fotosel1) == LOW){
    baslangiczaman=micros();
    while(digitalRead(fotosel1) == LOW);
    while(digitalRead(fotosel2) == HIGH);
    while(digitalRead(fotosel2) ==LOW);
    bitiszaman=micros();
    sureSaniye=(bitiszaman-baslangiczaman)/1000000.0;
    hiz=(mesafe/sureSaniye)*3.6;
    terminalyazdir();
  }
 
}
void terminalyazdir(){
  if(hiz > 70.0){
    Serial.print("Hiz sinirini astiniz! Hiziniz: ");
    Serial.println(hiz, 1);
  }
  else{
    Serial.print("Hiz sinirinin asagisindasiniz, Hiziniz: ");
    Serial.println(hiz, 1);
  }
}

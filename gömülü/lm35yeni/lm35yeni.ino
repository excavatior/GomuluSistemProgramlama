#define sensorPin A0

float Celsius, Fahrenheit, Kelvin, voltage;
int sensorValue;

void setup() {
  Serial.begin(9600);
  Serial.println("LM35 Sicaklik Olcumu Basladi");
  Serial.println("----------------------------");
}

void loop() {
  GetTemp();

  Serial.print("ADC: ");
  Serial.print(sensorValue);

  Serial.print("  Voltaj: ");
  Serial.print(voltage, 3);
  Serial.print(" V");

  Serial.print("  Celsius: ");
  Serial.print(Celsius, 1);
  Serial.print(" C");

  Serial.print("Kelvin: ");
  Serial.print(Kelvin, 1);
  Serial.print(" K");

  Serial.print("  Fahrenheit: ");
  Serial.print(Fahrenheit, 1);
  Serial.println(" F");

  delay(2000);
}

void GetTemp() {
  sensorValue = analogRead(sensorPin);
  
  voltage = sensorValue * 5.0 / 1023.0;

  Celsius = voltage * 100.0;
  Kelvin= Celsius + 273.15;
  Fahrenheit = (Celsius * 1.8) + 32.0;
}

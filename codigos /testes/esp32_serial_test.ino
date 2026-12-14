void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("ESP32 funcionando!");
}

void loop() {
  Serial.println("Teste serial");
  delay(1000);
}

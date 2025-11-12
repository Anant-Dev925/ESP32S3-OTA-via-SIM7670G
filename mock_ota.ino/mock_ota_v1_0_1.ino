void setup() {
  Serial.begin(115200);
  Serial.println("Mock OTA firmware v1.0.0 running");
}

void loop() {
  delay(2000);
  Serial.println("Hello from OTA firmware!");
}

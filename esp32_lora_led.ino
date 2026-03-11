/*************************************************
 * ESP32 + LR71 BYPASS MODE
 * - Raw data receive
 * - LED control via LoRa
 *************************************************/

#define LORA_RX 16
#define LORA_TX 17
#define LED_PIN 2

HardwareSerial loraSerial(2);

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.begin(115200);
  loraSerial.begin(115200, SERIAL_8N1, LORA_RX, LORA_TX);

  Serial.println("=================================");
  Serial.println(" ESP32 LR71 BYPASS MODE READY ");
  Serial.println(" Send '1' or '0' over LoRa ");
  Serial.println("=================================");
}

void loop() {

  // ---------- PC → LoRa ----------
  while (Serial.available()) {
    loraSerial.write(Serial.read());
  }

  // ---------- LoRa → ESP32 (RAW DATA) ----------
  while (loraSerial.available()) {
    char c = loraSerial.read();
    Serial.write(c);   // echo for debugging

    if (c == '1') {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("\nLED ON");
    }
    else if (c == '0') {
      digitalWrite(LED_PIN, LOW);
      Serial.println("\nLED OFF");
    }
  }
}

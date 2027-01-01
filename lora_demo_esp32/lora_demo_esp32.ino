#include <SPI.h>
#include <LoRa.h>

// ================= CONFIG =================
#define LORA_FREQ  433E6
#define SYNC_WORD  0x78   // Matches ENCRYPT 0x78 on your STM32 sender

#define LORA_SS    5
#define LORA_RST   14
#define LORA_DIO0  2      // Keep as 2 if still wired to GPIO 2

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n--- ESP32 LoRa Receiver ---");

  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(LORA_FREQ)) {
    Serial.println("Starting LoRa FAILED! Check wiring & 3.3V power.");
    while (1) {
      delay(1000);
    }
  }

  LoRa.setSyncWord(SYNC_WORD);
  Serial.println("LoRa init OK! Listening on 433 MHz (sync word 0x78)...");
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String received = "";
    while (LoRa.available()) {
      received += (char)LoRa.read();
    }

    Serial.print("RX: '");
    Serial.print(received);
    Serial.print("' | RSSI: ");
    Serial.print(LoRa.packetRssi());
    Serial.print(" dBm | SNR: ");
    Serial.println(LoRa.packetSnr());
  }
}

#define SCK 5                                                       // Definicion de los pines usados por LoRa
#define MISO 19
#define MOSI 27
#define SS 18
#define RST 14
#define DIO0 26
#define BAND 915E6                                                  // 433E6 for Asia, 866E6 for Europe, 915E6 for North America

#include <SPI.h>                                                    // Librerias para LoRa
#include <LoRa.h>                                                   // Librerias para LoRa

String LoRaData, json;
String lecturaSerial;

void setup() { 
  Serial.begin(115200);
  Serial.println("LoRa Receiver Test");
  
  SPI.begin(SCK, MISO, MOSI, SS);                                           // Pines SPI del LoRa
  LoRa.setPins(SS, RST, DIO0);                                              // Configuración del transmisor LoRa

  if (!LoRa.begin(BAND)) {
    Serial.println("Starting LoRa failed!");
    while (1);
  }

  Serial.println("LoRa Initializing OK!");
  delay(1500);                                                    // Esta espera es preventiva, espera a la conexión para no perder información  
}

void loop() {  
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    while (LoRa.available()) {
      LoRaData = LoRa.readString();
    }
    json = LoRaData;
    Serial.println(json);
  }

  if (Serial.available() > 0) {
    lecturaSerial = Serial.readStringUntil('\n');
    
    if (lecturaSerial == "1") {
      LoRa.beginPacket();
      LoRa.print("1");
      LoRa.endPacket();
    }
  }
}

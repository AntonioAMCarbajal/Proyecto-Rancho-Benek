#include <SPI.h>
#include <LoRa.h>

#define SCK   5
#define MISO  19
#define MOSI  27
#define SS    18
#define RST   14
#define DIO0  26
#define BAND  915E6

String LoRaData;
String lecturaSerial;

void setup() { 
  Serial.begin(115200);
  delay(500);
  
  SPI.begin(SCK, MISO, MOSI, SS);
  LoRa.setPins(SS, RST, DIO0);

  if (!LoRa.begin(BAND)) {
    while (1); // Si falla no imprime texto innecesario para no corromper la entrada de Node-RED
  }

  // AJUSTES OBLIGATORIOS PARA MÓDULOS 915MHz (SX1276)
  LoRa.setSyncWord(0xF3);
  LoRa.setTxPower(20, PA_OUTPUT_PA_BOOST_PIN);
}

void loop() {  
  // 1. Escuchar si llega la respuesta JSON desde el emisor en campo
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    LoRaData = "";
    while (LoRa.available()) {
      LoRaData += (char)LoRa.read();
    }
    
    LoRaData.trim(); // Limpia saltos de línea y espacios
    
    // Imprime el JSON PURO directamente a Node-RED por el puerto Serial
    if (LoRaData.length() > 0) {
      Serial.println(LoRaData);
    }
  }

  // 2. Escuchar la petición de Node-RED (Envío de "1")
  if (Serial.available() > 0) {
    lecturaSerial = Serial.readStringUntil('\n');
    lecturaSerial.trim(); // Elimina \r, \n o espacios enviados por Node-RED
    
    if (lecturaSerial == "1") {
      LoRa.beginPacket();
      LoRa.print("1");
      LoRa.endPacket();
    }
  }
}
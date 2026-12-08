#include <Wire.h>

#define I2C_SDA 21
#define I2C_SCL 22

void setup() {
  Serial.begin(115200);
  while (!Serial);
  
  Wire.begin(I2C_SDA, I2C_SCL);
  Serial.println("\n--- Escaneando bus I2C en GPIO 21 (SDA) y GPIO 22 (SCL) ---");
}

void loop() {
  byte error, address;
  int nDevices = 0;

  for (address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("Dispositivo I2C encontrado en la direccion 0x");
      if (address < 16) Serial.print("0");
      Serial.print(address, HEX);
      Serial.println(" !");
      nDevices++;
    } else if (error == 4) {
      Serial.print("Error desconocido en la direccion 0x");
      if (address < 16) Serial.print("0");
      Serial.println(address, HEX);
    }
  }

  if (nDevices == 0) {
    Serial.println("No se encontraron dispositivos I2C. Revisa conexiones, GND y alimentacion.\n");
  } else {
    Serial.println("Escaneo completado.\n");
  }

  delay(5000); // Volver a escanear cada 5 segundos
}
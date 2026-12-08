#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>
#include <ModbusMaster.h>

#define I2C_SDA      21
#define I2C_SCL      22
#define LCD_ADDR     0x27
#define DHTPIN       15
#define DHTTYPE      DHT22
#define RXD2         34
#define TXD2         4 
#define DE_RE_PIN    25
#define SENSOR_ID    1
#define BAUDRATE     9600
#define BLOCK_COUNT  7
#define MAX_RETRIES  3

// PINES LORA LILYGO 915MHz
#define LORA_SCK     5
#define LORA_MISO    19
#define LORA_MOSI    27
#define LORA_SS      18
#define LORA_RST     14  // Pin Reset estándar en LilyGO
#define LORA_DIO0    26
#define BAND         915E6

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(LCD_ADDR, 20, 4);
HardwareSerial rs485Serial(2); // UART2 del ESP32
ModbusMaster node;

bool dht22Valido = false;
int ciclosSinLecturaValida = 0;

float hum_dht22 = 0.0;
float temp_dht22 = 0.0;
float avg_temperatura = 0.0;
float avg_humedad = 0.0;
float avg_ec = 0.0;
float avg_ph = 0.0;
int avg_nitrogeno = 0;
int avg_fosforo = 0;
int avg_potasio = 0;

uint8_t lastModbusResult = 0;
unsigned long contadorPaquetes = 0;
String json_input, LoRaData;

void preTransmission();
void postTransmission();
bool readBlockRegisters(uint16_t start, uint16_t count, uint16_t *outBuf);
void leerDHT22();
void leerSensorSuelo7en1();
void actualizarPantallaLCD();
void enviarTramaLoRa();

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(DE_RE_PIN, OUTPUT);
  digitalWrite(DE_RE_PIN, LOW); // Modo recepción RS485 activado
  Wire.begin(I2C_SDA, I2C_SCL);
  
  lcd.init();
  lcd.backlight();
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Sistema de");
  lcd.setCursor(0, 1);
  lcd.print("Monitoreo Ambiental");
  lcd.setCursor(0, 2);
  lcd.print("y Nutricional");
  lcd.setCursor(0, 3);
  lcd.print("Iniciando");
  delay(500);
  lcd.print(".");
  delay(500);
  lcd.print(".");
  delay(500);
  lcd.print(".");
  delay(500);
  lcd.print(".");
  delay(5000);

  dht.begin();
  
  // CORREGIDO: 'false' deshabilita la solicitud de pull-up interno en GPIO 34 y elimina el error E (8686) gpio
  rs485Serial.begin(BAUDRATE, SERIAL_8N1, RXD2, TXD2, false);
  
  node.begin(SENSOR_ID, rs485Serial);
  node.preTransmission(preTransmission);
  node.postTransmission(postTransmission);

  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);
  lcd.clear();
  if (!LoRa.begin(BAND)) {
    Serial.println("Error, no se detecto el modulo LoRa");
    lcd.setCursor(0, 0);
    lcd.print("Error en el");
    lcd.setCursor(0, 1);
    lcd.print("modulo LoRa");
    while (1);
  }

  // AJUSTES RF NECESARIOS PARA MÓDULOS 915MHz (SX1276)
  LoRa.setSyncWord(0xF3);
  LoRa.setTxPower(20, PA_OUTPUT_PA_BOOST_PIN);

  Serial.println("Sistema Iniciado");
  lcd.setCursor(0, 0);
  lcd.print("Sistema Iniciado");
  lcd.setCursor(0, 1);
  lcd.print("con Exito");
  delay(500);
  lcd.print(".");
  delay(500);
  lcd.print(".");
  delay(500);
  lcd.print(".");
  delay(2000);
  
  leerDHT22();
  leerSensorSuelo7en1();
  actualizarPantallaLCD();
  leerSensorSuelo7en1();
  enviarTramaLoRa();
}

void loop() {
  int packetSize = LoRa.parsePacket();
  
  if (packetSize) {
    LoRaData = "";
    while (LoRa.available()) {
      LoRaData += (char)LoRa.read();
    }
  
    LoRaData.trim(); // Elimina saltos de línea (\r, \n) o espacios recibidos por RF
    json_input = LoRaData;
    Serial.println(json_input);
    
    if (json_input == "1") {
      // 1. Lectura del DHT22
      leerDHT22();
      // 2. Muestreo y promedio del sensor Modbus (Suelo 7en1)
      leerSensorSuelo7en1();
      // 3. Renderizado en LCD 20x4
      actualizarPantallaLCD();
      // 4. Envío de datos JSON por LoRa
      enviarTramaLoRa();
    }
  }
}

void preTransmission() {
  digitalWrite(DE_RE_PIN, HIGH); // Habilitar Transmisión RS485
  delayMicroseconds(50);
}

void postTransmission() {
  delayMicroseconds(50);
  digitalWrite(DE_RE_PIN, LOW);  // Habilitar Recepción RS485
}

bool readBlockRegisters(uint16_t start, uint16_t count, uint16_t *outBuf) {
  for (int attempt = 0; attempt < MAX_RETRIES; attempt++) {
    uint8_t res = node.readHoldingRegisters(start, count);
    lastModbusResult = res;

    if (res == node.ku8MBSuccess) {
      for (uint16_t i = 0; i < count; i++) {
        outBuf[i] = node.getResponseBuffer(i);
      }
      return true;
    }
    delay(100);
  }
  return false;
}

void leerDHT22() {
  float nuevaHum = dht.readHumidity();
  float nuevaTemp = dht.readTemperature();

  if (!isnan(nuevaHum) && !isnan(nuevaTemp)) {
    hum_dht22 = nuevaHum;
    temp_dht22 = nuevaTemp;
    dht22Valido = true;
    ciclosSinLecturaValida = 0;
  } else {
    dht22Valido = false;
    ciclosSinLecturaValida++;
  }
}

void leerSensorSuelo7en1() {
  float sum_humedad = 0.0;
  float sum_temperatura = 0.0;
  float sum_ec = 0.0;
  float sum_ph = 0.0;
  long sum_nitrogeno = 0;
  long sum_fosforo = 0;
  long sum_potasio = 0;
  int muestrasValidas = 0;

  //for (int i = 0; i < 10; i++) {
    uint16_t buf[BLOCK_COUNT];

    if (readBlockRegisters(0x0000, BLOCK_COUNT, buf)) {
      /*
      // 1. Humedad (%): REG0 / 10.0
      sum_humedad += (buf[0] / 10.0);
      
      // 2. Temperatura (°C): REG1 interpretado con signo (int16_t) / 10.0
      int16_t tempRaw = (int16_t)buf[1];
      sum_temperatura += (buf[1] / 10.0);
      
      // 3. EC: REG2 / 1000.0 (dS/m)
      sum_ec += (buf[2] / 1000.0);
      
      // 4. pH: REG3 / 10.0
      sum_ph += (buf[3] / 10.0);
      
      // 5. NPK (mg/kg): REG4, REG5, REG6
      sum_nitrogeno += buf[4];
      sum_fosforo   += buf[5];
      sum_potasio   += buf[6];
      //muestrasValidas++;
    */
    avg_temperatura = (buf[0] / 10.0);
    avg_humedad     = (buf[1] / 10.0);
    avg_ec          = (buf[2] / 1000.0);
    avg_ph          = (buf[3] / 10.0);
    avg_nitrogeno   = buf[4];
    avg_fosforo     = buf[5];
    avg_potasio     = buf[6];
    //}
    //delay(40);
  }

  //if (muestrasValidas > 0) {
    /*avg_humedad     = sum_humedad / muestrasValidas;
    avg_temperatura = sum_temperatura / muestrasValidas;
    avg_ec          = sum_ec / muestrasValidas;
    avg_ph          = sum_ph / muestrasValidas;
    avg_nitrogeno   = sum_nitrogeno / muestrasValidas;
    avg_fosforo     = sum_fosforo / muestrasValidas;
    avg_potasio     = sum_potasio / muestrasValidas;*/
  //}
}

void actualizarPantallaLCD() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp:");
  lcd.print(avg_temperatura, 1);
  lcd.print("C");
  lcd.setCursor(11, 0);
  lcd.print("Hum:");
  lcd.print(avg_humedad, 1);
  lcd.print("%");

  lcd.setCursor(0, 1);
  lcd.print("EC:");
  lcd.print(avg_ec, 2);
  lcd.print("dS/m");
  lcd.setCursor(12, 1);
  lcd.print("pH:");
  lcd.print(avg_ph, 1);

  lcd.setCursor(0, 2);
  lcd.print("N:");
  lcd.print(avg_nitrogeno);
  lcd.setCursor(7, 2);
  lcd.print("P:");
  lcd.print(avg_fosforo);
  lcd.setCursor(14, 2);
  lcd.print("K:");
  lcd.print(avg_potasio);

  // Fila 3: DHT22 Ambiente
  lcd.setCursor(0, 3);
  lcd.print("Temp:");
  lcd.print(temp_dht22, 1);
  lcd.print(dht22Valido ? "C " : "C*");
  lcd.print("Hum:");
  lcd.print(hum_dht22, 0);
  lcd.print(dht22Valido ? "%" : "%*");
}

void enviarTramaLoRa() {
  String json = "{\"TempSuelo\":" + String(avg_temperatura, 1) +
                ",\"HumSuelo\":" + String(avg_humedad, 1) +
                ",\"EC\":" + String(avg_ec, 2) +
                ",\"pH\":" + String(avg_ph, 1) +
                ",\"Nitrogeno\":" + String(avg_nitrogeno) +
                ",\"Fosforo\":" + String(avg_fosforo) +
                ",\"Potasio\":" + String(avg_potasio) +
                ",\"TempAmbiente\":" + String(temp_dht22, 1) +
                ",\"HumAmbiente\":" + String(hum_dht22, 1) +
                ",\"DHT22_Estado\":\"" + String(dht22Valido ? "OK" : "ERROR") + "\"}";

  Serial.print("TX LoRa (#");
  Serial.print(contadorPaquetes);
  Serial.println(") -> ");
  Serial.println(json);

  LoRa.beginPacket();
  LoRa.print(json);
  LoRa.endPacket();
}
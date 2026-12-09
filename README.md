# Proyecto Rancho Benek

## Descripción General del Proyecto

El **Proyecto Rancho Benek** consiste en monitorear a distancia un cultivo de vainilla utilizando la tecnología **LoRa** para comunicación por radiofrecuencia, evitando depender siempre de internet o señal 3G/4G/5G. Aunque el proyecto está pensado para funcionar en modalidad offline, se implementó una modalidad con acceso a internet que permite consultar toda la información a través de un enlace web y una aplicación móvil.

---

## Componentes

| No. | Descripción | Cantidad | Unidad |
| :---: | :--- | :---: | :---: |
| 1 | Tarjeta de desarrollo LilyGO | 2 | Piezas |
| 2 | Eliminador 9 V a 1 A | 1 | Pieza |
| 3 | Conector tipo plug hembra | 1 | Pieza |
| 4 | Bornera 2 terminales | 6 | Piezas |
| 5 | Bornera 3 terminales | 1 | Pieza |
| 6 | Portafusible tipo europeo | 1 | Pieza |
| 7 | Fusible 0.5 A europeo | 1 | Pieza |
| 8 | Switch mini | 1 | Pieza |
| 9 | Regulador de voltaje LM2596 | 1 | Pieza |
| 10 | Módulo MAX485 TTL-RS485 | 1 | Pieza |
| 11 | Display LCD 20x4 con adaptador I2C | 1 | Pieza |
| 12 | Sensor DHT22 | 1 | Pieza |
| 13 | Sensor 7 en 1 | 1 | Pieza |
| 14 | Cables USB-A a Micro-USB | 1 | Pieza |
| 15 | Placa de Circuito Impreso (PCB) | 1 | Pieza |
| 16 | Alambre para protoboard | 6 | Metros |
| 17 | Termofit | 20 | Piezas |
| 18 | Pines header hembra-macho | 4 | Piezas |

---

## Programas Utilizados

1. Node.js 24.23.0
2. Node-RED v5.0.10
3. Grafana 13.4.0
4. phpMyAdmin
5. Arduino IDE

---

## Arquitectura

El sistema está diseñado de la siguiente manera:

![Arquitectura](https://github.com/AntonioAMCarbajal/Proyecto-Rancho-Benek/blob/main/Imagenes/Arquitectura%20del%20sistema.jpg "Arquitectura")

Las tarjetas **LilyGO** fueron configuradas para comunicarse entre ellas de forma **half-duplex**, es decir, alternan el rol de emisor o de receptor según la circunstancia:

1. El servidor envía una señal por puerto serial cuando debe solicitarse el dato adquirido en campo.
2. Ese dato viaja a la tarjeta que se encuentra conectada a la computadora y posteriormente envía por LoRa un paquete de información para solicitar el muestreo.
3. La tarjeta en campo recibe esta información y devuelve un paquete con los datos, el cual recepcionará la tarjeta conectada al servidor del sistema.

---

## Puesta en Operación

La primera parte de la puesta en operación del sistema se centrará en la configuración del servidor, la **Raspberry Pi 5**, y posteriormente se abordará la programación y operación de las placas electrónicas (hardware).

### 1. Instalación del Sistema Operativo

1. Descargar el sistema operativo a través del siguiente enlace, el cual corresponde a la página oficial: [Descargar Raspi OS](https://www.raspberrypi.com/software/operating-systems/ "Descargar Raspi OS").
2. Descargar e instalar el programa oficial para grabar memorias microSD que proporciona la página oficial e iniciar el programa: [Raspberry Pi Imager](https://www.raspberrypi.com/software/ "Raspberry Pi Imager").
3. Seguir los pasos que indica el programa: seleccionar la tarjeta Raspberry Pi, elegir la opción **"Usar Personalizado"**, buscar y seleccionar la imagen del sistema operativo descargada anteriormente, seleccionar el dispositivo de almacenamiento (microSD) y proceder a cargar el sistema operativo.
4. Conectar la microSD a la Raspberry Pi y energizarla para que inicie el sistema.
5. Configurar usuarios, contraseñas, redes Wi-Fi y actualizar el sistema para contar con las librerías más recientes:
   ```bash
   sudo apt update && sudo apt upgrade -y

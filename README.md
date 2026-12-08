# Proyecto-Rancho-Benek
### Descripción General del proyecto

El proyecto consiste en monitorear a distancia un cultivo de vainilla utilizando la tecnología LoRa para comunicación por radiofrecuencia, evitando depender siempre de internet o señal 3G/4G/5G. Aunque el proyecto esta pensado para funcionar en modalidad offline, se implementó una modalidad con acceso a internet que permite consultar toda la información a través de un enlace y una aplicación móvil que muestra toda la información.

### Componentes

|No.|Descripción|Cantidad|Unidad|
| :------------: | :------------: | :------------: | :------------: |
|1|Tarjeta de desarrollo Lilygo|2|Piezas|
|2|Eliminador 9v a 1A|1|Pieza|
|3|Conector tipo plug hembra|1|Pieza|
|4|Bornera 2 terminales|6|Piezas|
|5|Bornera 3 terminales|1|Pieza|
|6|Porta fusible tipo europeo|1|Pieza|
|7|Fusible 0.5 A europeo|1|Pieza|
|8|Switch mini|1|Pieza|
|9|Regulador de voltaje LM2596|1|Pieza|
|10|Modulo MAX485 TTL-RS485|1|Pieza|
|11|Display LCD 20x4 con adaptador i2c|1|Pieza|
|12|Sensor DHT22|1|Pieza|
|13|Sensor 7 en 1|1|Pieza|
|14|Cables USB A-Micro USB|1|Pieza|
|15|Placa de Circuito Impreso|1|Pieza|
|16|Alambre para protoboard|6|Metros|
|17|Termofit|20|Piezas|
|18|Pines header hembra-macho|4|Piezas|

### Programas utilizados
1. Node.js 24.23.0
2. Node-RED v5.0.10
3. Grafana 13.4.0
4. phpmyadmin
5. Arduino IDE

### Arquitectura

![Arquitectura](https://github.com/AntonioAMCarbajal/Proyecto-Rancho-Benek/blob/main/Imagenes/Arquitectura%20del%20sistema.jpg "Arquitectura")

### Puesta en operación

El proyecto consiste en el monitoreo de macronutrientes primarios con un sensor 7 en 1 (temperatura, humedad, conductividad electrica, ph, nitrogeno, fosforo y potasio) y la medición de parametros ambientales (temperatura y humedad) con un sensor DHT22. Incorpora una tarjeta de desarrollo LilyGo en sitio y otra en la recepción.

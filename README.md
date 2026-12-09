# Proyecto Rancho Benek: Sistema de Monitoreo Ambiental y de Macronutrientes

![Estado del Proyecto](https://img.shields.io/badge/Estado-En_Desarrollo-brightgreen)
![Hardware](https://img.shields.io/badge/Hardware-ESP32_LoRa_%7C_Raspberry_Pi_5-blue)
![Software](https://img.shields.io/badge/Software-Node--RED_%7C_Grafana_%7C_MariaDB-orange)

## Descripción General del Proyecto

El **Proyecto Rancho Benek** consiste en un sistema telemétrico para el monitoreo remoto de parámetros ambientales y macronutrientes de suelo en un cultivo de vainilla. El sistema utiliza tecnología **LoRa (Long Range)** para la comunicación inalámbrica por radiofrecuencia, garantizando la transmisión de datos en zonas agrícolas sin depender de cobertura celular (3G/4G/5G) o conexión permanente a internet.

Aunque la arquitectura central está diseñada para operar de manera completamente autónoma en **modalidad *offline*** (almacenamiento y visualización local), integra también una **modalidad en línea** que permite consultar los registros históricos y en tiempo real mediante un enlace web y una aplicación móvil dedicada.

---

## Lista de Materiales y Componentes (BOM)

| No. | Descripción del Componente | Cantidad | Unidad |
| :---: | :--- | :---: | :---: |
| 1 | Tarjeta de desarrollo LilyGO TTGO LoRa32 | 2 | Piezas |
| 2 | Eliminador de corriente de 9 V a 1 A | 1 | Pieza |
| 3 | Conector tipo *plug* hembra (Jack DC) | 1 | Pieza |
| 4 | Bornera de 2 terminales | 6 | Piezas |
| 5 | Bornera de 3 terminales | 1 | Pieza |
| 6 | Portafusible tipo europeo | 1 | Pieza |
| 7 | Fusible europeo de 0.5 A | 1 | Pieza |
| 8 | Interruptor (*switch*) mini | 1 | Pieza |
| 9 | Regulador de voltaje *step-down* LM2596 | 1 | Pieza |
| 10 | Módulo convertidor TTL a RS485 (MAX485) | 1 | Pieza |
| 11 | Pantalla LCD 20x4 con adaptador I2C | 1 | Pieza |
| 12 | Sensor digital de temperatura y humedad DHT22 | 1 | Pieza |
| 13 | Sensor multiparámetro de suelo 7 en 1 (Modbus RS485) | 1 | Pieza |
| 14 | Cable USB-A a Micro-USB / USB-C | 1 | Pieza |
| 15 | Placa de Circuito Impreso (PCB) personalizada | 1 | Pieza |
| 16 | Alambre para *protoboard* / cableado interno | 6 | Metros |
| 17 | Tubo termorretráctil (*termofit*) | 20 | Piezas |
| 18 | Pines *header* hembra-macho | 4 | Piezas |

---

## Stack Tecnológico y Programas Utilizados

* **Entorno de ejecución:** Node.js `v24.23.0` (gestionado mediante NVM)
* **Orquestación de flujos IoT:** Node-RED `v5.0.10`
* **Visualización de datos y analítica:** Grafana `v13.4.0`
* **Gestión de base de datos:** MariaDB / MySQL con phpMyAdmin
* **Desarrollo de firmware:** Arduino IDE (C++ para ESP32)

---

## Arquitectura del Sistema

El sistema opera bajo un esquema de comunicación **half-duplex** entre dos nodos **LilyGO LoRa32**, alternando roles de emisor y receptor mediante un protocolo de solicitud-respuesta (*polling*):

![Arquitectura del sistema](https://github.com/AntonioAMCarbajal/Proyecto-Rancho-Benek/blob/main/Imagenes/Arquitectura%20del%20sistema.jpg "Arquitectura del sistema")

1. **Solicitud desde el servidor:** El servidor local (Raspberry Pi 5) envía un comando de disparo (`"1"`) a través del puerto serial hacia la tarjeta LilyGO receptora conectada por USB.
2. **Transmisión LoRa (Downlink):** La tarjeta base transmite un paquete por radiofrecuencia solicitando una nueva lectura al nodo instalado en el cultivo.
3. **Adquisición y respuesta (Uplink):** El nodo de campo recibe la petición, consulta el sensor de suelo 7 en 1 (vía Modbus RS485) y el sensor ambiental DHT22, actualiza su pantalla LCD local y devuelve un paquete LoRa con las mediciones.
4. **Almacenamiento y despliegue:** El nodo receptor entrega los datos por serial a Node-RED, el cual los procesa y almacena en la base de datos local para su visualización en Grafana y sincronización en la nube.

---

## Guía de Puesta en Operación

La implementación se divide en dos etapas principales: la configuración del servidor local en la **Raspberry Pi 5** y la programación/despliegue del hardware en campo.

### Parte 1: Configuración del Servidor (Raspberry Pi 5)

#### 1. Instalación del Sistema Operativo
1. Descarga la imagen oficial del sistema operativo desde el portal de Raspberry Pi: [Descargar Raspberry Pi OS](https://www.raspberrypi.com/software/operating-systems/).
2. Descarga e instala la herramienta oficial para grabar imágenes en tarjetas microSD: [Raspberry Pi Imager](https://www.raspberrypi.com/software/).
3. Abre **Raspberry Pi Imager**, selecciona el modelo de placa (**Raspberry Pi 5**), elige la opción **"Usar personalizado"** para cargar la imagen descargada y selecciona tu memoria microSD como dispositivo de destino.
4. Inserta la memoria microSD en la Raspberry Pi 5 y conéctala a la alimentación eléctrica para iniciar el sistema.
5. Completa la configuración inicial (usuario, contraseña, conexión Wi-Fi/Ethernet) y actualiza los paquetes del sistema ejecutando en la terminal:
   `sudo apt update && sudo apt upgrade -y'


#### 2. Instalación de los Programas

##### Node.js
1. Para instalar **Node.js** en su versión más estable, visita la página oficial [Node.js](https://nodejs.org/es/download) y sigue los comandos de instalación sugeridos por el fabricante, los cuales se detallan a continuación.
2. Descarga e instala **NVM** (*Node Version Manager*):
   ```bash
   curl -o- [https://raw.githubusercontent.com/nvm-sh/nvm/v0.40.7/install.sh](https://raw.githubusercontent.com/nvm-sh/nvm/v0.40.7/install.sh) | bash
   ```
3. Carga NVM en la sesión actual sin necesidad de reiniciar la *shell*:
   ```bash
   \. "$HOME/.nvm/nvm.sh"
   ```
4. Descarga e instala Node.js:
   ```bash
   nvm install 26
   ```
5. Verifica la versión instalada de Node.js (debería mostrar `v26.14.0`):
   ```bash
   node -v
   ```
6. Verifica la versión instalada de npm (debería mostrar `11.21.3`):
   ```bash
   npm -v
   ```

##### Node-RED
1. Descarga e instala **Node-RED** siguiendo las indicaciones del portal oficial [Node-RED](https://nodered.org/docs/getting-started/raspberrypi) mediante el siguiente comando:
   ```bash
   bash <(curl -sL [https://github.com/node-red/linux-installers/releases/latest/download/install-update-nodered-deb](https://github.com/node-red/linux-installers/releases/latest/download/install-update-nodered-deb))
   ```
Para ingresar a la ventana principal de NodeRED, es necesario colocar en el navegador la siguiente dirección, que apunta al servidor local y al puerto 1880.
   `localhost:1880`
   
##### Grafana
Para instalar **Grafana**, dirígete al siguiente enlace oficial y sigue las instrucciones correspondientes a la arquitectura del equipo: [Grafana](https://grafana.com/grafana/download?pg=get&plcmt=selfmanaged-box1-cta1) o copia y pega este comando tomado de la fuente oficial bajo la arquitectura Linux on ARM64, Ubuntu and Debian (ARM64).
   ```bash
   sudo apt-get install -y adduser libfontconfig1 musl
   wget https://dl.grafana.com/grafana-enterprise/release/13.4.0/grafana-enterprise_13.4.0_47910217634_linux_arm64.deb
   sudo dpkg -i grafana-enterprise_13.4.0_47910217634_linux_arm64.deb
   ```

Grafana, al igual que NodeRED, corre en el servidor local en el puerto 3000, y se accede a través de la siguiente dirección en el navegador, siempre y cuando se encuentre habilitado el servicio.
`localhost:3000`

#### 3. Automatización de Servicios

##### Node-RED
Para ejecutar **Node-RED** como servicio —de modo que inicie automáticamente junto con el sistema operativo—, realiza el siguiente procedimiento (aplicable cuando Node-RED fue instalado dentro de **NVM**):

1. Crea el archivo de definición del servicio en `systemd` copiando y pegando este bloque completo en la terminal y presionando `Enter`:
   ```bash
   sudo tee /etc/systemd/system/nodered.service > /dev/null << 'EOF'
   [Unit]
   Description=Node-RED graphical event wiring tool
   Wants=network.target
   After=network.target

   [Service]
   Type=simple
   User=luis-reyes
   Group=luis-reyes
   WorkingDirectory=/home/luis-reyes
   Environment="PATH=/home/luis-reyes/.nvm/versions/node/v24.23.0/bin:/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin"
   ExecStart=/home/luis-reyes/.nvm/versions/node/v24.23.0/bin/node-red
   Restart=on-failure
   RestartSec=10

   [Install]
   WantedBy=multi-user.target
   EOF
   ```

2. Recarga `systemd` y habilita el arranque automático ejecutando estos dos comandos para que el sistema reconozca el nuevo servicio y lo active en cada inicio:
   ```bash
   sudo systemctl daemon-reload
   sudo systemctl enable nodered.service
   ```
   Como confirmación, aparecerá el mensaje `Created symlink /etc/systemd/system/multi-user.target.wants/nodered.service → /etc/systemd/system/nodered.service`.

3. Inicia el servicio y comprueba su estado:
   ```bash
   sudo systemctl start nodered.service
   sudo systemctl status nodered.service
   ```

#### Grafana
Cuando se instala Grafana en Raspberry Pi OS (mediante repositorio apt o paquete .deb), el instalador crea automáticamente su unidad de systemd llamada grafana-server, aunque viene deshabilitada por defecto para no consumir memoria hasta que el usuario la active.

1. Habilitar el servicio para que arranque al encender la Raspberry Pi:
   `sudo systemctl daemon-reload`
   `sudo systemctl enable grafana-server`
La terminal responderá con Synchronizing state of grafana-server.service... y creará el enlace simbólico en multi-user.target.wants.

2. Inicia el servidor en segundo plano:
   `sudo systemctl start grafana-server`

3. Para comprobar que el servicio esta corriendo se puede ejecutar el siguiente comando:
   `sudo systemctl status grafana-server`

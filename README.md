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
El sistema esta diseñado de la siguiente manera:
![Arquitectura](https://github.com/AntonioAMCarbajal/Proyecto-Rancho-Benek/blob/main/Imagenes/Arquitectura%20del%20sistema.jpg "Arquitectura")

Las tarjetas LILYGO fueron configuradas para comunicarse entre ellas de forma half-duplex, es decir, que tienen el rol de emisor o de receptor segun la circunstancia. Por ejemplo, el servidor envia una señal por puerto serial cuando debe de solicitarse el dato adquirido en campo, por consiguiente, ese dato viaja a la tarjeta que se encuentra conectada a la computadora y posteriormente envia por LoRa un paquete de información para solicitar el muestreo. Luego, la tarjeta en campo recibe esta información y devuelve un paquete con los datos, que recepcionará la tarjeta conectada al servidor del sistema.

### Puesta en operación
La primera parte de la puesta en operación del sistema se centrará en la configuración del servidor, la Raspberry pi 5, y porteriormente se abordará el tema de la programación y operación de las placas electrónicas, es decir, el hardware.

1. Instalación del Sistema Operativo
a. Descargar el sistema operativo a través del siguiente enlace: [Descargar Raspi OS](https://www.raspberrypi.com/software/operating-systems/ "Descargar Raspi OS") el cual corresponde a la pagina oficial.
b. Descargar e instalar el programa oficial para bootear memorias microSD que proporciona la pagina oficial e iniciar el programa: [Raspberry Pi Imager](https://www.raspberrypi.com/software/ "Raspberry Pi Imager")
c. Seguir los pasos que menciona el programa, es decir, la seleccion de la tarjeta Raspberry, seleccionar la opción de "Usar Personalizado", buscar y seleccionar la imagen del sistema operativo que se descargo anteriormente, seleccionar el almacenamiento (Micro SD) y proceder a cargar el sistema operativo.
d. Se conecta la micro SD a la raspberry pi y se energiza para que inicie el sistema.
e. Configurar usuarios, contraseñas, redes wifi y actualizar, para que tenga las librerias mas recientes.

2. Instalación de los programas
   Descargar node.js en su versión más estable, para ello deberá visitar la pagina y seguir los comandos de instalación que sugiere el fabricante: [Node.js](https://nodejs.org/es/download)
- Descarga e instala nvm: curl -o- https://raw.githubusercontent.com/nvm-sh/nvm/v0.40.7/install.sh | bash
- En lugar de reiniciar la shell: \. "$HOME/.nvm/nvm.sh"
- Descarga e instala Node.js: nvm install 26
- Verifica la version de Node.js: node -v # DeberÃa mostrar "v26.14.0".
- Verifica version de npm: npm -v # Deber­a mostrar "11.21.3".

   Descargar Node-RED a través del siguiente enlace [Node-RED](https://nodered.org/docs/getting-started/raspberrypi). 'bash <(curl -sL https://github.com/node-red/linux-installers/releases/latest/download/install-update-nodered-deb)'
  Para correr node-RED como servicio, es decir, que inicie cuando el sistema arranque, sin que un usuario lo inicialice.
  Node-RED instalado dentro de NVM (Node Version Manager)
  Como no se instaló con el script del sistema de Raspberry Pi, systemd no tiene registrado el servicio nodered.service. Puedes crear el archivo del servicio manualmente apuntando exactamente a esa ruta de NVM para que arranque solo al encender la Raspberry Pi. Sigue estos pasos en la terminal:

  
Crea el archivo del servicio en systemd:
Copia y pega este bloque completo en la terminal y presiona Enter:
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

Recarga systemd y habilita el arranque automático:
Ejecuta estos dos comandos para que el sistema reconozca el nuevo servicio y lo active en cada inicio:
'sudo systemctl daemon-reload'
'sudo systemctl enable nodered.service'
Verificación: Aparecerá el mensaje Created symlink /etc/systemd/system/multi-user.target.wants/nodered.service → /etc/systemd/system/nodered.service

Inicia el servicio ahora mismo y comprueba su estado:
Arranca Node-RED y verifica que esté corriendo sin errores:
'sudo systemctl start nodered.service'
'sudo systemctl status nodered.service'

Verificación: Verás en texto verde active (running). Presiona la tecla q para salir de esa vista y abre http://localhost:1880 en el navegador para confirmar que carga tu entorno.

Para instalar grafana, debe dirigirse al siguiente enlace: [Grafana](https://grafana.com/grafana/download?pg=get&plcmt=selfmanaged-box1-cta1)

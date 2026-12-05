<div align="center">

<img src="imagenes/UADER_FCyT_logo.png" alt="UADER – Facultad de Ciencia y Tecnología" width="420">

# Brazo Robot Cartesiano

### Brazo Robot con integración PLC · Node-RED · Arduino

**Licenciatura en Automatización y Control de Procesos Industriales**
Universidad Autónoma de Entre Ríos · Facultad de Ciencia y Tecnología · Ciclo lectivo 2026

![PLC](https://img.shields.io/badge/PLC-Siemens%20S7--315F-009999?style=flat-square&logo=siemens&logoColor=white)

![Arduino](https://img.shields.io/badge/Arduino-Mega%202560-00979D?style=flat-square&logo=arduino&logoColor=white)
![PlatformIO](https://img.shields.io/badge/PlatformIO-C%2B%2B-F5822A?style=flat-square&logo=platformio&logoColor=white)
![HMI](https://img.shields.io/badge/HMI-TP%20177B%206%22-005F87?style=flat-square)

<img src="imagenes/brazo_animacion.gif" alt="Animación del brazo robot" width="340">

</div>

---

## Resumen

El proyecto consiste en un brazo robot de tres ejes lineales (X, Y, Z) y una garra neumática (eje G), destinado a trasladar latas desde una cinta transportadora hacia una estantería de tres niveles. La versión 2, documentada en este repositorio, conserva el hardware del proyecto base y rediseña la arquitectura de control y comunicación: el **PLC Siemens S7-315F PN/DP actúa como cerebro del sistema**, **Node-RED** reemplaza al programa Python/Snap7 y al SCADA anteriores como nodo intermedio y servidor del dashboard, y el **Arduino Mega 2560** ejecuta el movimiento físico.

## Objetivos

- Implementar un control preciso de posición mediante motores paso a paso y de corriente continua.
- Garantizar la detección de posición y la seguridad con sensores ópticos, finales de carrera y encoders.
- Comunicar PLC, Node-RED y Arduino de forma bidireccional, con confirmación de cada orden y supervisión de la comunicación.
- Permitir la operación y supervisión desde un dashboard web y desde la HMI del PLC.
- Almacenar las rutinas tanto en la EEPROM del Arduino como en el PLC.

## Arquitectura

<div align="center">
<img src="imagenes/Gemini_Generated_Image_eoq65veoq65veoq6.jpg" alt="Esquema de control del brazo robot" width="800">
</div>

| Nivel | Dispositivo | Responsabilidad |
|---|---|---|
| Lógica principal | PLC Siemens S7-315F PN/DP | Rutinas, modos manual, automático y aprendizaje; emisión de órdenes con número de orden (`CmdId`); supervisión mediante Watchdog |
| Intermedio | PC industrial con Node-RED | Lectura de órdenes por S7comm, traducción a comandos serie, retorno de posición, estado y fallas; servidor del dashboard |
| Ejecución | Arduino Mega 2560 | Máquina de estados, control de motores, vigilancia de finales de carrera, almacenamiento en EEPROM |
| Operación local | HMI Siemens TP 177B 6″ | Mando y supervisión sobre las marcas del PLC, independiente de Node-RED |

**Protocolo de orden con confirmación:** el PLC modifica `CmdId` → Node-RED detecta la orden nueva (ciclo de 200 ms), la envía al Arduino y confirma recepción con `AckId` → el Arduino ejecuta e informa su posición periódicamente → al alcanzar el destino (tolerancia del 3 %, estable durante 1 s) Node-RED activa `RobotListo`. Un latido (`LatidoNR`) permite al PLC detectar la caída de Node-RED.

### Enlaces de comunicación

| Enlace | Medio | Parámetros |
|---|---|---|
| Node-RED ↔ PLC | Ethernet, S7comm | IP `192.168.0.60`, puerto 102, rack 0, slot 2 |
| Node-RED ↔ Arduino | USB serie | `COM9`, 115200 baudios |
| Navegador ↔ Node-RED | HTTP / WebSocket | Puerto 1880 |
| HMI ↔ PLC | PROFINET (marcas M) | — |

## Hardware

| Eje | Actuador | Driver | Sensado |
|---|---|---|---|
| X, Y | Motor paso a paso NEMA 17 | TB6600 | Encoder incremental, sensores ópticos y finales de carrera |
| Z | Motor de corriente continua | L298N | Encoder incremental, sensores ópticos y finales de carrera |
| G (garra) | Motor de corriente continua / actuador neumático | L298N · electroválvulas con placa de relés | Sensor Hall de ángulo P3022 V1 CW360, finales de carrera |

Alimentación: fuente ATX (5 V / 12 V) para lógica, sensores y drivers; fuente regulable de 24 V CC para actuadores y módulos de potencia.

## Seguridad

Ante el accionamiento de un final de carrera, el firmware pausa el programa, corta todos los motores y señala el eje afectado (códigos 24, 25 y 26 para X, Y y Z). La recuperación se realiza mediante una orden de rearme desde el PLC, que habilita una ventana de gracia de 8 s para liberar el eje por jog. El desplazamiento manual opera con criterio de hombre muerto: si Node-RED deja de recibir la orden durante 1,5 s, el movimiento se detiene.

| Código | Significado |
|---|---|
| 24 / 25 / 26 | Final de carrera en X / Y / Z |
| 30 | El brazo se detuvo lejos del destino |
| 31 · 32 · 34 | Jog inválido · orden desconocida · posición mal formada |
| 33 · 35 | Arduino pausado (requiere rearme) · rearme sin confirmar |

## Estructura del repositorio

```text
.
├── Informe.pdf                       # Informe técnico completo (v2)
├── imagenes/                         # Logos, esquema y animación
├── arduino mega_Brazo Robot/         # Firmware (PlatformIO)
│   ├── platformio.ini
│   ├── src/main.cpp                  # Lazo principal
│   └── lib/
│       ├── Comunicacion/             # Protocolo serie y telemetría
│       ├── Funciones/                # Máquina de estados y programas (EEPROM)
│       ├── MotorPP_X · MotorPP_Y/    # Ejes paso a paso
│       ├── MotorCC_Z · MotorCC_G/    # Ejes de corriente continua
│       ├── Electrovalvulas/          # Garra neumática
│       └── Seguridad/                # Finales de carrera
└── node red_ Servidor/               # Servidor Node-RED
    ├── flow.json                     # Flujo «Brazo robótico»
    ├── settings.js
    ├── rutinas_propias.csv           # Rutinas definidas por el usuario
    └── Arrancar.bat
```

## Firmware (Arduino Mega 2560)

El lazo principal ejecuta cinco tareas: comunicación serie, máquina de estados, control de motores, seguridad y envío de estado. Se almacenan hasta **3 programas de 100 puntos y 20 partes** en EEPROM, con indicador de validez por programa.

```text
Estados: GARRA · HOME · MOVER · APRENDER · SELECCIONAR · EJECUTAR · BORRAR · BORRAR_Ult · ESPERAR · APAGAR_M
```

| Comando | Función |
|---|---|
| `X+ X- Y+ Y- Z+ Z- G+ G-` / `ND` | Jog por eje / detención |
| `X=..;Y=..;Z=..;G=..` | Ir a posición (0 a 100 %) |
| `H` · `G_A` · `G_C` | Home · abrir garra · cerrar garra |
| `P1 P2 P3` · `SAVE` · `E_S` · `BU_T` · `DEL` | Selección, guardado y borrado de programas |
| `RUN` · `BE` · `BP` · `REARME` | Ejecutar / reanudar · emergencia · parada · rearme |

**Compilación y carga:**

```bash
cd "arduino mega_Brazo Robot"
pio run -t upload
```

Dependencias gestionadas por PlatformIO: `br3ttb/PID` y `robtillaart/RunningMedian`.

## Servidor Node-RED y dashboard

**Requisitos:** Node.js, Node-RED y los nodos `@flowfuse/node-red-dashboard`, `node-red-contrib-s7comm` (1.1.6) y `node-red-node-serialport`.

**Ejecución:** iniciar `Arrancar.bat` dentro de `node red_ Servidor/` y abrir:

| URL | Contenido |
|---|---|
| `http://localhost:1880/robot/brazo` | Dashboard: vista del brazo, jog, posicionamiento por porcentaje, programas y registro |
| `http://localhost:1880/robot/historicos` | Gráficos históricos de X, Y, Z y G |
| `http://localhost:1880/` | Editor de Node-RED |

El dashboard bloquea sus propios comandos mientras el PLC tiene una rutina en marcha (`RutinaEnMarcha`).

## Programa del PLC y HMI

El programa se desarrolló en TIA Portal. Los bloques principales son `Robot_Cmd` (FB20), `Robot_Manual` (FB21), `Robot_Auto` (FB22), `Robot_Watchdog` (FB23), `Robot_Aprender` (FB2) y `Robot_HMI` (FC20), junto con cinco rutinas predeterminadas almacenadas en bloques de datos. El mapa completo de variables (`%MW1100` a `%MW1128`), las pantallas de la HMI y los diagramas eléctricos se detallan en el [informe técnico](Informe.pdf).

## Documentación

El archivo [`Informe.pdf`](Informe.pdf) contiene el desarrollo completo: hardware, comunicación, lógica de control, supervisión, pruebas, conclusiones y anexos (códigos fuente, diagramas de conexión y tablas de señales).

## Autoría

| | |
|---|---|
| **Alumno** | Fabricio David Gallo |
| **Profesor** | Ing. Patricio Bellingeri |
| **Carrera** | Licenciatura en Automatización y Control de Procesos Industriales |
| **Institución** | Universidad Autónoma de Entre Ríos (UADER) – Facultad de Ciencia y Tecnología |

[![GitHub](https://img.shields.io/badge/GitHub-FDavidGallo-181717?style=flat-square&logo=github)](https://github.com/FDavidGallo)
[![LinkedIn](https://img.shields.io/badge/LinkedIn-Fabricio%20David%20Gallo-0A66C2?style=flat-square&logo=linkedin&logoColor=white)](https://linkedin.com/in/fabricio-david-gallo-28468a1bb)

# Brazo robot v2 - qué se cambió y cómo aplicarlo

Entregables:

| Archivo | Qué es |
|---|---|
| `Brazo_Robot_Arduino_v2.zip` | Proyecto PlatformIO completo (misma estructura que el original) |
| `03_Servidor_v2.zip` | Carpeta del servidor Node-RED con `flows.json` corregido |
| `PLC_SCL_v2.zip` | 5 fuentes SCL para importar en TIA Portal (FB2, FB20, FB21, FB22, FC20) |

**Orden recomendado:** 1) firmware, 2) Node-RED, 3) PLC. Sin 1 y 2 el PLC rechaza todas las órdenes (falla 4).

---

## 1. Firmware Arduino

Archivos tocados: `src/main.cpp`, `lib/Comunicacion/*`, `lib/Funciones/*`, `lib/Seguridad/*`, `lib/Electrovalvulas/*`. Los motores no se tocaron.

**Lo que ahora emite** (lo que Node-RED esperaba y no llegaba):
- `POS,X:..,Y:..,Z:..,G:..` cada 200 ms, en 0-100 %. Se envía también mientras está pausado. No sale hasta terminar el seteo de los 4 ejes.
- `GARRA,CERRADA` / `GARRA,ABIERTA` al cambiar, y cada 2 s como refresco.

**Comandos nuevos:**
- `X=40;Y=60;Z=20;G=80` (cualquier subconjunto, se limita a 0-100). Usa el mismo mecanismo que `Home()`. Responde `GOTO_OK`, o `ERR_GOTO` si no entiende nada.
- `REARME`: sale de `programaPausado`, descarta órdenes pendientes y responde `REARMADO`. Tras rearmar, **los finales de carrera se ignoran 8 s** (`REARME_GRACIA_MS` en `Funciones.h`) para poder sacar el eje con jog; pasado ese tiempo, si sigue sobre el final de carrera vuelve a pausar.
- Estando pausado, todo comando salvo `REARME`, `RUN`, `BE`, `BP`, `ND`, `SC_A`, `SC_D` se rechaza con `ERR_PAUSADO`. Antes quedaba pendiente y se ejecutaba solo al reanudar.

**Otros arreglos:**
- Al dispararse un final de carrera ahora se cortan los motores (`ParadaSegura()`); antes `MOTORES()` dejaba de correr y los pines quedaban como estaban.
- El estado `GARRA` se quedaba repitiendo `delay(500)` en cada vuelta del loop, frenando todo; ahora se ejecuta una sola vez.
- `Serial.setTimeout(50)` para que `readStringUntil` no bloquee 1 s.

**Verificado:** compila sin errores contra un stub de Arduino (solo sintaxis). **No probado en el equipo.**

## 2. Node-RED

- **Faltaba el reloj.** El Cerebro necesita un mensaje `tick` cada 100 ms y ningún nodo lo generaba: no se escribían AckId, LatidoNR ni RobotConectado. Agregué el nodo `Reloj 100 ms`.
- Código de orden **8 = rearme** → manda `REARME` y espera `REARMADO` (si no llega en 3 s, falla 35).
- Códigos de falla nuevos: **33** Arduino pausado (no pisa un 24/25/26 ya activo), **34** posición mal formada, **35** sin confirmación de rearme.
- Al llegar un final de carrera se vacía la cola de comandos y se corta el jog.
- Dashboard: botón **Rearmar** y textos para `REARMADO`, `ERR_PAUSADO`, `GOTO_OK`.

Probé la función del Cerebro con una simulación (orden 8, `REARMADO`, falla 24, sin respuesta → 35, GOTO). Para aplicar: reemplazar `nodered_data/flows.json` y reiniciar con `iniciar_servidor.bat`.

## 3. PLC (TIA Portal V14, CPU 315F)

**Antes de importar, crear en la tabla "Puente Robot":**
- Variable `BtnRearme`, Bool, `%M1143.2` (visible y accesible desde HMI).
- Constante de usuario `CMD_REARME`, Int, `8`.

**Importar:** *Fuentes externas > Agregar nueva fuente externa* → elegir cada `.scl` → clic derecho > *Generar bloques* (confirmar que reemplace los existentes) → compilar todo el PLC. Si TIA marca error en la declaración de `TON` (cambia según el tipo de CPU), copiar solo el cuerpo (desde `BEGIN`) al bloque existente; la única declaración nueva es `MemRearme` (Static, Bool) y `EvRearme` (Temp, Bool) en FB21.

| Bloque | Cambio | Punto |
|---|---|---|
| FB2 Robot_Aprender | Escribe `RutinasInfo.PasosRutinaN := PasoGrabar` al guardar; baja los `BtnGuardarN`; solo guarda con robot conectado, sin falla, sin NR caído y sin rutina en marcha (avisa en `EstadoDelRobot`) | P1, P2, P6, P8 |
| FB20 Robot_Cmd | Con `FallaActiva` devuelve el código real de `FallaRobot` en vez de un 3 fijo; se quitó el comentario viejo | P4, P8 |
| FB21 Robot_Manual | Rearme con `BtnRearme` → `CMD_REARME`, siempre habilitado; se consume solo | P3 |
| FB22 Robot_Auto | Texto de `EstadoDelRobot` distinto por código de falla | P4 |
| FC20 Robot_HMI | Solo arranca si la rutina predeterminada está entre 1 y 5; si no, avisa | P5 |

Detalles que conviene saber:
- Como el largo de la rutina pasa a ser el último paso guardado, **volver a grabar un paso intermedio recorta la rutina hasta ese paso**.
- FB21 cambia su interfaz estática: TIA regenera las instancias DB10 y DB16 al compilar (se reinician sus valores).
- DB18 conserva los valores 5, 6, 8, 2, 6 hasta que se grabe cada rutina.

### Códigos de falla (`FallaRobot` / `ErrCmd` / `AutoCodFallo`)
1 sin Ack · 2 sin RobotListo a tiempo · 3 falla sin código · 4 sin Node-RED/Arduino · 24/25/26 final de carrera X/Y/Z · 30 no llegó al destino · 31 jog inválido · 32 orden desconocida · 33 Arduino pausado · 34 posición mal formada · 35 sin confirmación de rearme.

---

## Lo que NO está incluido

- **HMI (H1 a H8):** no puedo generar el proyecto del TP177B. Para el rearme el HMI necesita un botón con `ActivarBit BtnRearme`, y una variable para `FallaRobot` si se quiere mostrar la causa.
- **P7 (reanudar / reiniciar):** es opcional según el informe y no lo implementé.

## Qué probar primero en el equipo
1. Abrir el monitor serie: deben verse líneas `POS,...` y `GARRA,...`.
2. Con Node-RED corriendo: `RobotConectado` y `LatidoNR` deben cambiar en el PLC.
3. Desde el dashboard: `X=50;Y=50;Z=50;G=50` y comprobar que `POS` converge (también el signo y la escala de X/Y/Z, que se calculan igual que en `MoverX/Y/Z`).
4. Provocar un final de carrera y rearmar: comprobar que 8 s alcanzan para sacar el eje.

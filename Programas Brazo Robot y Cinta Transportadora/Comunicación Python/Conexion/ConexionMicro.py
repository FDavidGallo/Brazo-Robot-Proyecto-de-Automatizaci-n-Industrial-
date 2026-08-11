import serial
import time
import threading
import queue
from Escritura.Escribir import escribir_marca

# Cola global para mensajes recibidos del micro
cola_micro = queue.Queue()

# Variables globales
micro = None
hilo_lectura = None
hilo_lectura_activo = False


# ---------------------------------------------------------
# Conexión con el microcontrolador
# ---------------------------------------------------------
def conectar_micro(port="COM5", baudrate=115200, timeout=0.1):
    """Abre y guarda el objeto serial en la variable global `micro`.
       Devuelve el objeto serial."""
    global micro
    if micro is not None and getattr(micro, "is_open", False):
        return micro

    micro = serial.Serial(
        port=port,
        baudrate=baudrate,
        timeout=timeout,
        write_timeout=timeout,
        dsrdtr=False
    )
    print("🔌 Conectado al microcontrolador")
    return micro


# ---------------------------------------------------------
# Desconexión del microcontrolador
# ---------------------------------------------------------
def desconectar_micro():
    """Cierra el puerto y detiene el hilo de lectura."""
    global micro, hilo_lectura_activo

    hilo_lectura_activo = False
    time.sleep(0.05)

    if micro and getattr(micro, "is_open", False):
        try:
            micro.close()
        except Exception as e:
            print(f"⚠️ Error cerrando puerto: {e}")

    print("🔻 Microcontrolador desconectado")


# ---------------------------------------------------------
# Descartar mensajes de arranque
# ---------------------------------------------------------
def flush_boot_messages(ser=None):
    """Descarta mensajes de boot. Acepta opcionalmente un objeto serial
       o usa el global `micro` si no se pasa `ser`."""
    global micro
    target = ser if ser is not None else micro
    if target is None:
        return

    time.sleep(1)  # esperar un poco al inicio
    try:
        while getattr(target, "in_waiting", 0) > 0:
            target.readline()
    except Exception:
        pass


# ---------------------------------------------------------
# Hilo de lectura
# ---------------------------------------------------------
def leer_micro_en_hilo():
    """Función que coloca mensajes recibidos en cola_micro."""
    global micro, hilo_lectura_activo, cola_micro

    while hilo_lectura_activo:
        try:
            if micro and getattr(micro, "in_waiting", 0) > 0:
                msg = micro.readline().decode(errors="ignore").strip()
                if msg:
                    cola_micro.put(msg)
        except Exception as e:
            print(f"⚠️ Error leyendo del micro en hilo: {e}")

        time.sleep(0.01)


# ---------------------------------------------------------
# Iniciar hilo de lectura
# ---------------------------------------------------------
def iniciar_hilo_lectura(micro_obj=None):
    """Inicia el hilo de lectura. Acepta opcionalmente el objeto serial
       (mantiene compatibilidad con tu código actual)."""
    global micro, hilo_lectura, hilo_lectura_activo

    if micro_obj is not None:
        micro = micro_obj

    if micro is None:
        raise RuntimeError("Micro no conectado. Llamá primero a conectar_micro().")

    if hilo_lectura_activo:
        return  

    hilo_lectura_activo = True
    hilo_lectura = threading.Thread(target=leer_micro_en_hilo, daemon=True)
    hilo_lectura.start()
    print("📡 Hilo de lectura iniciado")


# ---------------------------------------------------------
# Resetear micro desde Python
# ---------------------------------------------------------
def resetear_micro():
    """Cierra y reabre el puerto para provocar el reset del micro,
       reinicia el hilo de lectura."""
    global micro, hilo_lectura_activo

    print("🔄 Reseteando Arduino...") 

    try:
        # 1) detener hilo
        hilo_lectura_activo = False
        time.sleep(0.05)

        # 2) cerrar puerto si está abierto
        if micro and getattr(micro, "is_open", False):
            try:
                micro.close()
            except Exception as e:
                print(f"⚠️ Error cerrando puerto para reset: {e}")

        time.sleep(1)  # esperar que se reinicie

        # 3) reabrir puerto (esto provoca reset)
        if micro is None:
            raise RuntimeError("Objeto serial `micro` no existe. Usá conectar_micro() antes.")
        try:
            micro.open()
        except Exception as e:
            # si falló al reabrir, intentar reconectar desde cero
            print(f"⚠️ Error abriendo puerto después de reset: {e}. Intentando reconectar...")
            port = getattr(micro, "port", "COM5")
            baud = getattr(micro, "baudrate", 115200)
            micro = conectar_micro(port=port, baudrate=baud)

        time.sleep(1)  # dejar iniciar bootloader

        # 4) reiniciar hilo de lectura
        iniciar_hilo_lectura()
        
        print("✅ Arduino reiniciado correctamente")

    except Exception as e:
        print(f"❌ Error al resetear el micro: {e}")

def procesar_trayectorias(msg, plc):
    global Trayectorias_P1, Trayectorias_P2, Trayectorias_P3

    try:
        if "_" not in msg:
            return

        programa, numero = msg.split("_")
        numero = int(numero)

        # Limitar entre 0 y 100
        numero = max(0, min(100, numero))

        if programa == "P1":
            Trayectorias_P1 = numero
            escribir_marca(plc, 311, numero)   
            print(f"📦 Trayectorias P1 actualizadas a {numero}")

        elif programa == "P2":
            Trayectorias_P2 = numero
            escribir_marca(plc, 313, numero)   
            print(f"📦 Trayectorias P2 actualizadas a {numero}")

        elif programa == "P3":
            Trayectorias_P3 = numero
            escribir_marca(plc, 315, numero)   
            print(f"📦 Trayectorias P3 actualizadas a {numero}")

    except Exception as e:
        print(f"⚠️ Error procesando mensaje de trayectorias '{msg}': {e}")

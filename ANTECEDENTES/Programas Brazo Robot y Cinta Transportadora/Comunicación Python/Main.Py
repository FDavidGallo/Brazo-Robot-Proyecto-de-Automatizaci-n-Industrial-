from Conexion.ConexionSnap7 import conectar_plc, desconectar_plc
from Escritura.Escribir import escribir_db_real, escribir_bit_marca, escribir_bit_db, escribir_marca
from Lectura.Leer import (
    leer_marca,
    leer_entrada,
    leer_salida,
    leer_db_real,
    leer_bit_marca,
    leer_bit_entrada,
    leer_bit_salida,
    leer_bit_db,
)
import time
from Conexion.ConexionMicro import (
    conectar_micro,
    desconectar_micro,
    flush_boot_messages,
    iniciar_hilo_lectura,
    cola_micro,
    resetear_micro,
    procesar_trayectorias
)
from collections import deque


# Diccionario de marcas ↔ comandos
COMANDOS = {
    (300, 0): "LATA_LISTA",  # Lata en cinta
    (303, 2): "M_A",  # Modo Aprendizaje
    (302, 0): "X+",  # Eje X +
    (302, 1): "X-",  # Eje X -
    (302, 2): "Y+",  # Eje Y +
    (302, 3): "Y-",  # Eje Y -
    (302, 4): "Z+",  # Eje Z +
    (302, 5): "Z-",  # Eje Z -
    (302, 6): "G+",  # Eje Garra +
    (302, 7): "G-",  # Eje Garra -
    (303, 1): "G_A",  # Abrir garra
    (303, 0): "G_C",  # Cerrar garra
    (303, 3): "SAVE",  # Guardar trayectoria
    (303, 6): "DEL",  # Limpiar programa
    (303, 7): "RUN",  # Iniciar programa (Pulsador de marcha)
    (303, 4): "New_T",  # Nueva Trayectoria
    (303, 5): "ND",  # No hacer nada
    (306, 1): "BU_T", # Borrar ultima trayectoria
    (306, 4): "E_S", # Esperar Señal de la lata
    (306, 5): "H", # Volver a home
    (306, 6): "BE", # Parada de emergencia
    (306, 7): "BP", # Pulsador de parada 
    (318, 2): "R",  # Resetear Micro
}

MAPEO_INFORMACION = {
    "0": 0,   # nada
    "1": 1,   # ejecutando programa 1
    "2": 2,   # ejecutando programa 2
    "3": 3,   # ejecutando programa 3
    "4": 4,   # programa finalizado            
    "5": 5,   # Programa Eliminado con Éxito.  
    "6": 6,   # Programa Detenido.             
    "7": 7,   # Última Trayectoria Eliminada con Éxito.  
    "8": 8,   # Esperando Siguiente Trayectoria...
    "9": 9,   # Nueva Trayectoria Guardada con Éxito.   
    "10": 10, # No hay puntos para borrar.
    "11": 11, # Programa lleno!
    "12": 12, # Programa invalido! 
    "13": 13, # Programa sin trayectorias. 
    "14": 14, # Memoria vacía. 
    "15": 15, # Guardado en memoria.
}
MAPEO_ESTADO_ROBOT = {
    "16": 16, # Robot en reposo
    "17": 17, # Desplazando Eje X...
    "18": 18, # Desplazando Eje Y...
    "19": 19, # Desplazando Eje Z...
    "20": 20, # Desplazando Eje G...
    "21": 21, # Garra abierta 
    "22": 22, # Garra cerrada 
    "23": 23, # Desplazando al origen...  
    "24": 24, # Eje X en falla
    "25": 25, # Eje Y en falla
    "26": 26, # Eje Z en falla
    "27": 27, # Reseteando...
    "28": 28, # Seteando posición inicial...
}
def main():
    print("Ejecutando bucle principal (Ctrl + C para detener)...")

    # --- Conectar al PLC ---
    plc = conectar_plc("192.168.0.60")
    time.sleep(2)

    # --- Conectar al microcontrolador ---
    micro = conectar_micro()
    time.sleep(2)
    flush_boot_messages(micro)  # Limpiar mensajes de arranque
    iniciar_hilo_lectura(micro)
    
    # Tiempo que dura el seteo inicial del brazo (en segundos)
    TIEMPO_SETEO_ROBOT = 40   # <-- Ajustalo después según medición real (Segundos)
    # Informar al PLC que el robot está en seteo inicial
    robot_en_seteo = True
    t_inicio_seteo = time.time() 
    escribir_marca(plc, 317, 28)  # Robot en seteo inicial

    # Diccionario para guardar estados anteriores de cada marca
    estados_anteriores = {}

    # Guardar último programa enviado 
    ultimo_programa = None  

     # Bucle principal
    try:
        while True:

            # Manejar el tiempo de seteo inicial del robot
            if robot_en_seteo:
                escribir_marca(plc, 317, 28)  # Robot en seteo inicial
                tiempo_transcurrido = time.time() - t_inicio_seteo
                if tiempo_transcurrido >= TIEMPO_SETEO_ROBOT:
                    robot_en_seteo = False
                    escribir_marca(plc, 317, 16)  # Robot en reposo
                    print("✅ Seteo inicial del robot completado.")

            
            for (byte, bit), comando in COMANDOS.items():
                estado = leer_bit_marca(plc, byte, bit)
                estado_anterior = estados_anteriores.get((byte, bit), False)

                # Caso especial: LATA_LISTA
                if comando == "LATA_LISTA":
                    if estado and not estado_anterior:
                        micro.write(b"SC_A\n")
                        print("📤 Enviado al Arduino: SC_A")
                    elif not estado and estado_anterior:
                        micro.write(b"SC_D\n")
                        print("📤 Enviado al Arduino: SC_D")
                    estados_anteriores[(byte, bit)] = estado
                    continue  # pasar al próximo comando
                
                # Si es New_T o PE no resetear la marca automáticamente ya que se usa para visualizar 
                if comando == "New_T" or comando == "PE" or comando == "ND" or comando == "R":
                    if estado and not estado_anterior:
                        micro.write((comando + "\n").encode())
                        print(f"📤 Enviado al Arduino: {comando}")
                    estados_anteriores[(byte, bit)] = estado
                    continue  # pasar al próximo comando

                # Enviar solo si pasa de 0 -> 1
                if estado and not estado_anterior:

                    # Enviar comando al micro
                    micro.write((comando + "\n").encode())
                    print(f"📤 Enviado al Arduino: {comando}")

                    # Consumir la marca (resetear a 0)
                    try:
                        escribir_bit_marca(plc, byte, bit, 0)
                    except Exception as e:
                        print(f"⚠ Error al resetear marca {(byte,bit)}: {e}")

                # Guardar estado actual
                estados_anteriores[(byte, bit)] = estado


            # Leer marcas relevantes del PLC
            try:
                ### --- Lecturas de bits --- ###
                bit_prog_ejecutando = leer_bit_marca(plc, 303, 7)
                bit_parada = leer_bit_marca(plc, 306, 6)
                bit_pe = leer_bit_marca(plc, 306, 7)
                bit_esperando_trayectoria = leer_bit_marca(plc, 303, 4)
                bit_sin_trayectorias_1 = leer_bit_marca(plc, 303, 6)
                bit_sin_trayectorias_2 = leer_bit_marca(plc, 306, 1)
                bit_robot_reposo = leer_bit_marca(plc, 303, 5)     

                # Ejes
                eje_x = leer_bit_marca(plc, 302, 0) or leer_bit_marca(plc, 302, 1)
                eje_y = leer_bit_marca(plc, 302, 2) or leer_bit_marca(plc, 302, 3)
                eje_z = leer_bit_marca(plc, 302, 4) or leer_bit_marca(plc, 302, 5)
                eje_g = leer_bit_marca(plc, 302, 6) or leer_bit_marca(plc, 302, 7)

                # Programa
                programa_raw = leer_marca(plc, 304, 2)
                programa_actual = int.from_bytes(programa_raw, byteorder="big")

                # Contadores trayectorias
                tray_P1 = leer_marca(plc, 311, 1)
                tray_P2 = leer_marca(plc, 313, 1)
                tray_P3 = leer_marca(plc, 315, 1)

            except Exception as e:
                print(f"❌ Error general leyendo el PLC: {e}")
                continue 

            # Cambio de programa
            if programa_actual != ultimo_programa:
                if programa_actual == 2:
                    micro.write(b"P1\n")
                    print("📤 Enviado al Arduino: P1")
                elif programa_actual == 4:
                    micro.write(b"P2\n")
                    print("📤 Enviado al Arduino: P2")
                elif programa_actual == 8:
                    micro.write(b"P3\n")
                    print("📤 Enviado al Arduino: P3")

                ultimo_programa = programa_actual
            
            # si se esta seteando el robot, no hacer nada
            if robot_en_seteo:
                continue
            try:
                if bit_prog_ejecutando:
                    if ultimo_programa == 2:
                        escribir_marca(plc, 308, 1)
                    elif ultimo_programa == 4:
                        escribir_marca(plc, 308, 2)
                    elif ultimo_programa == 8:
                        escribir_marca(plc, 308, 3)

                if bit_parada or bit_pe:
                    escribir_marca(plc, 308, 6)

                elif bit_esperando_trayectoria:
                    escribir_marca(plc, 308, 8)

                elif bit_sin_trayectorias_1 or bit_sin_trayectorias_2:
                    if ultimo_programa == 2 and int(tray_P1[0]) == 0:
                        escribir_marca(plc, 308, 10)
                    elif ultimo_programa == 4 and int(tray_P2[0]) == 0:
                        escribir_marca(plc, 308, 10)
                    elif ultimo_programa == 8 and int(tray_P3[0]) == 0:
                        escribir_marca(plc, 308, 10)

                try:
                    if ultimo_programa == 2 and int(tray_P1[0]) == 100:
                        escribir_marca(plc, 308, 11)
                    elif ultimo_programa == 4 and int(tray_P2[0]) == 100:
                        escribir_marca(plc, 308, 11)
                    elif ultimo_programa == 8 and int(tray_P3[0]) == 100:
                        escribir_marca(plc, 308, 11)
                except:
                    pass

                # Reset del micro
                if leer_bit_marca(plc, 318, 2):
                    # Iniciar seteo inicial del robot
                    robot_en_seteo = True
                    t_inicio_seteo = time.time()
                    resetear_micro()
                    escribir_bit_marca(plc, 318, 2, 0) 

                if bit_robot_reposo:
                    escribir_marca(plc, 317, 16)

                # Estados de ejes
                if eje_x: escribir_marca(plc, 317, 17)
                elif eje_y: escribir_marca(plc, 317, 18)
                elif eje_z: escribir_marca(plc, 317, 19)
                elif eje_g: escribir_marca(plc, 317, 20)                                    

            except Exception as e:
                print(f"Error general en lógica de estados: {e}")


            ######################################       
            # Leer mensajes pendientes del micro (de la cola)
            while not cola_micro.empty():
                respuesta = cola_micro.get()
                print(f"💬 Arduino dice: {respuesta}")
            ######################################
                
               # Procesar trayectorias
                if respuesta.startswith(("P1_", "P2_", "P3_")):
                    procesar_trayectorias(respuesta, plc)   

                if respuesta and respuesta in ("4", "5", "7", "9", "23", "24", "25", "26"):
                    
                    if respuesta == "4":
                        escribir_marca(plc, 308, 4)     # Programa finalizó 
                    
                    elif respuesta == "5":
                        escribir_marca(plc, 308, 5)     # Programa eliminado con éxito
                        # Limpiar marca de programa en ejecución
                        if ultimo_programa == 2:
                            escribir_marca(plc, 311, 0)    # Limpiar contador de trayectorias
                        elif ultimo_programa == 4:
                            escribir_marca(plc, 313, 0)    # Limpiar contador de trayectorias   
                        elif ultimo_programa == 8:
                            escribir_marca(plc, 315, 0)    # Limpiar contador de trayectorias
                    
                    elif respuesta == "23":
                        escribir_marca(plc, 317, 23)    # Robot volviendo al origen
                    
                    elif respuesta == "24":             
                        escribir_marca(plc, 317, 24)    # Eje X en falla
                        escribir_bit_marca(plc, 320, 0, 1)  # Activar alarma de falla eje X
                    
                    elif respuesta == "25":
                        escribir_marca(plc, 317, 25)    # Eje Y en falla
                        escribir_bit_marca(plc, 320, 1, 1)  # Activar alarma de falla eje Y
                    
                    elif respuesta == "26":
                        escribir_marca(plc, 317, 26)    # Eje Z en falla
                        escribir_bit_marca(plc, 320, 2, 1)  # Activar alarma de falla eje Z
                    
                    # Para contar las trayectorias guardadas
                    elif respuesta == "9":                
                        if ultimo_programa == 2:
                            Trayectorias_P1 = leer_marca(plc, 311, 1)
                            # Obtener el primer elemento de la lista si es una lista
                            if isinstance(Trayectorias_P1, list) and len(Trayectorias_P1) > 0:
                                Trayectorias_P1 = Trayectorias_P1[0]
                            try:
                                Trayectorias_P1 = int(Trayectorias_P1)
                                Trayectorias_P1 += 1
                                escribir_marca(plc, 311, Trayectorias_P1)
                                escribir_marca(plc, 308, 9)  # Nueva trayectoria guardada con éxito
                            except (TypeError, ValueError) as e:
                                print(f"Error con Trayectorias_P1: {e}, valor: {Trayectorias_P1}")
                                
                        elif ultimo_programa == 4:
                            Trayectorias_P2 = leer_marca(plc, 313, 1)
                            if isinstance(Trayectorias_P2, list) and len(Trayectorias_P2) > 0:
                                Trayectorias_P2 = Trayectorias_P2[0]
                            try:
                                Trayectorias_P2 = int(Trayectorias_P2)
                                Trayectorias_P2 += 1
                                escribir_marca(plc, 313, Trayectorias_P2)
                                escribir_marca(plc, 308, 9)  # Nueva trayectoria guardada con éxito
                            except (TypeError, ValueError) as e:
                                print(f"Error con Trayectorias_P2: {e}, valor: {Trayectorias_P2}")
                                
                        elif ultimo_programa == 8:
                            Trayectorias_P3 = leer_marca(plc, 315, 1)
                            if isinstance(Trayectorias_P3, list) and len(Trayectorias_P3) > 0:
                                Trayectorias_P3 = Trayectorias_P3[0]
                            try:
                                Trayectorias_P3 = int(Trayectorias_P3)
                                Trayectorias_P3 += 1
                                escribir_marca(plc, 315, Trayectorias_P3)
                                escribir_marca(plc, 308, 9)  # Nueva trayectoria guardada con éxito
                            except (TypeError, ValueError) as e:
                                print(f"Error con Trayectorias_P3: {e}, valor: {Trayectorias_P3}")
                    
                    # Para eliminar la ultima trayectoria guardada
                    elif respuesta == "7":                
                        if ultimo_programa == 2:
                            Trayectorias_P1 = leer_marca(plc, 311, 1)
                            if isinstance(Trayectorias_P1, list) and len(Trayectorias_P1) > 0:
                                Trayectorias_P1 = Trayectorias_P1[0]
                            try:
                                Trayectorias_P1 = int(Trayectorias_P1)
                                if Trayectorias_P1 > 0:
                                    Trayectorias_P1 -= 1
                                    escribir_marca(plc, 311, Trayectorias_P1)
                                    escribir_marca(plc, 308, 7)  # Última trayectoria eliminada con éxito
                            except (TypeError, ValueError) as e:
                                print(f"Error con Trayectorias_P1: {e}, valor: {Trayectorias_P1}")
                                
                        elif ultimo_programa == 4:
                            Trayectorias_P2 = leer_marca(plc, 313, 1)
                            if isinstance(Trayectorias_P2, list) and len(Trayectorias_P2) > 0:
                                Trayectorias_P2 = Trayectorias_P2[0]
                            try:
                                Trayectorias_P2 = int(Trayectorias_P2)
                                if Trayectorias_P2 > 0: 
                                    Trayectorias_P2 -= 1   
                                    escribir_marca(plc, 313, Trayectorias_P2)
                                    escribir_marca(plc, 308, 7)  # Última trayectoria eliminada con éxito
                            except (TypeError, ValueError) as e:
                                print(f"Error con Trayectorias_P2: {e}, valor: {Trayectorias_P2}")
                                
                        elif ultimo_programa == 8: 
                            Trayectorias_P3 = leer_marca(plc, 315, 1)
                            if isinstance(Trayectorias_P3, list) and len(Trayectorias_P3) > 0:
                                Trayectorias_P3 = Trayectorias_P3[0]
                            try:
                                Trayectorias_P3 = int(Trayectorias_P3)
                                if Trayectorias_P3 > 0:
                                    Trayectorias_P3 -= 1
                                    escribir_marca(plc, 315, Trayectorias_P3)
                                    escribir_marca(plc, 308, 7)  # Última trayectoria eliminada con éxito
                            except (TypeError, ValueError) as e:
                                print(f"Error con Trayectorias_P3: {e}, valor: {Trayectorias_P3}")     
                
    except KeyboardInterrupt:
        print("\n🛑 Programa detenido por el usuario.")
    finally:
        plc.disconnect()
        micro.close()
        print("🔌 Conexiones cerradas correctamente.")


if __name__ == "__main__":
    main()

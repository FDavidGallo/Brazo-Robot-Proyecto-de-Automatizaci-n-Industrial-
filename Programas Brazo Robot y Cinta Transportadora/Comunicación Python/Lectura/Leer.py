from Conexion.ConexionSnap7 import get_real
from snap7.util import get_bool

# ===============================
# 📘 Funciones de Lectura
# ===============================


def leer_marca(plc, direccion, cantidad):
    datos = plc.mb_read(direccion, cantidad)
    return list(datos)

def leer_entrada(plc, direccion, cantidad):
    datos = plc.eb_read(direccion, cantidad)
    return list(datos)

def leer_salida(plc, direccion, cantidad):
    datos = plc.ab_read(direccion, cantidad)
    return list(datos)

def leer_db_real(plc, db_num, start, size=4):
    raw_data = plc.db_read(db_num, start, size)
    return get_real(raw_data, 0)

def leer_db_byte(plc, db_num, start, size=1):
    return list(plc.db_read(db_num, start, size))


# ===============================
# 📘  Leeer bits
# ===============================

def leer_bit_marca(plc, byte_address, bit_position):
    """
    Lee un bit específico de las marcas (MB)
    :param plc: Cliente Snap7
    :param byte_address: Dirección del byte (ej. 0 para MB0)
    :param bit_position: Posición del bit (0-7)
    :return: Estado del bit (True/False) o None si hay error
    """
    try:
        byte_data = leer_marca(plc, byte_address, 1)
        return get_bool(bytearray(byte_data), 0, bit_position)
    except Exception as e:
        print(f"Error leyendo MB{byte_address}.{bit_position}: {str(e)}")
        return None

def leer_bit_entrada(plc, byte_address, bit_position):
    """
    Lee un bit específico de las entradas (IB)
    """
    try:
        byte_data = leer_entrada(plc, byte_address, 1)
        return get_bool(bytearray(byte_data), 0, bit_position)
    except Exception as e:
        print(f"Error leyendo IB{byte_address}.{bit_position}: {str(e)}")
        return None

def leer_bit_salida(plc, byte_address, bit_position):
    """
    Lee un bit específico de las salidas (QB)
    """
    try:
        byte_data = leer_salida(plc, byte_address, 1)
        return get_bool(bytearray(byte_data), 0, bit_position)
    except Exception as e:
        print(f"Error leyendo QB{byte_address}.{bit_position}: {str(e)}")
        return None

def leer_bit_db(plc, db_num, byte_address, bit_position):
    """
    Lee un bit específico de un DB (DBX)
    """
    try:
        byte_data = leer_db_byte(plc, db_num, byte_address, 1)
        return get_bool(bytearray(byte_data), 0, bit_position)
    except Exception as e:
        print(f"Error leyendo DB{db_num}.DBX{byte_address}.{bit_position}: {str(e)}")
        return None
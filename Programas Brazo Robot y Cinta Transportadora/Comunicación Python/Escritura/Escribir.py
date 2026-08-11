
from Conexion.ConexionSnap7 import set_real   
from Lectura.Leer import leer_marca, leer_salida, leer_db_byte
from snap7.util import set_bool


# ===============================
# ✍️ Funciones de Escritura
# ===============================

def escribir_marca(plc, direccion, valores):
    if isinstance(valores, int):
        valores = [valores]
    data = bytearray(valores)
    plc.mb_write(direccion, len(data), data)

def escribir_salida(plc, direccion, valores):
    if isinstance(valores, int):
        valores = [valores]
    data = bytearray(valores)
    plc.ab_write(direccion, len(data), data)

def escribir_db_real(plc, db_num, start, valor):
    data = bytearray(4)
    set_real(data, 0, float(valor))
    plc.db_write(db_num, start, data)

def escribir_db_byte(plc, db_num, start, valores):
    if isinstance(valores, int):
        valores = [valores]
    data = bytearray(valores)
    plc.db_write(db_num, start, data)


# ===============================
# ✍️  Escribir Bits
# ===============================

def escribir_bit_marca(plc, byte_address, bit_position, value):

    try:
        # Leer byte actual
        current_data = leer_marca(plc, byte_address, 1)
        byte_data = bytearray(current_data)
        
        # Modificar bit
        set_bool(byte_data, 0, bit_position, value)
        
        # Escribir byte modificado
        escribir_marca(plc, byte_address, byte_data)
        return True
    except Exception as e:
        print(f"Error escribiendo MB{byte_address}.{bit_position}: {str(e)}")
        return False

def escribir_bit_salida(plc, byte_address, bit_position, value):
    try:
        current_data = leer_salida(plc, byte_address, 1)
        byte_data = bytearray(current_data)
        set_bool(byte_data, 0, bit_position, value)
        escribir_salida(plc, byte_address, byte_data)
        return True
    except Exception as e:
        print(f"Error escribiendo QB{byte_address}.{bit_position}: {str(e)}")
        return False

def escribir_bit_db(plc, db_num, byte_address, bit_position, value):
    try:
        current_data = leer_db_byte(plc, db_num, byte_address, 1)
        byte_data = bytearray(current_data)
        set_bool(byte_data, 0, bit_position, value)
        escribir_db_byte(plc, db_num, byte_address, byte_data)
        return True
    except Exception as e:
        print(f"Error escribiendo DB{db_num}.DBX{byte_address}.{bit_position}: {str(e)}")
        return False


import snap7 
from snap7.util import get_real, set_real


# ===============================
# 🔌 Conexión con el PLC
# ===============================
def conectar_plc(ip, rack=0, slot=2):
    plc = snap7.client.Client()
    plc.connect(ip, rack, slot)
    print("✅ Conectado al PLC")
    return plc

def desconectar_plc(plc):
    plc.disconnect()
    print("✅ Desconectado del PLC")
    return plc


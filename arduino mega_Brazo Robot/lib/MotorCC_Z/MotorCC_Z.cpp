#include <MotorCC_Z.h>

long minZ = 0;
long maxZ = 0;
long posicionZ;
long totalZ;
int PosicionActualZ = 0;  // Contador de pulsos del encoder del eje Z
float PorcentajeZ = 0;      // Almacenar valor del eje Z
long EnSeteoZ = 1;
long Iniciar_EncoderZ = 0;
bool LlegueZ = false;
bool CONFIG_Z = false; 
bool FinZ_Arriba = false;
bool FinZ_Abajo = false;

static void PararMotorZ()
{
  digitalWrite(in1_Z, LOW);
  digitalWrite(in2_Z, LOW);
}

//////MOVIMIENTO DEL EJE Z//////
void ConfiguracionZ()
{
  pinMode(LED_BUILTIN, OUTPUT);
  // Configurar pines del puente H como salida
  pinMode(in1_Z, OUTPUT);
  pinMode(in2_Z, OUTPUT);

  // Configurar pines de los encoders como entrada
  pinMode(encoderZ_A, INPUT);
  pinMode(encoderZ_B, INPUT);

  // El encoder cuenta desde el principio: sin sensores hace falta para detectar el atasco
  PosicionActualZ = 0;
  Iniciar_EncoderZ = 1;

  // Configurar interrupciones para leer los encoders
  attachInterrupt(digitalPinToInterrupt(encoderZ_A), readEncoderZ, CHANGE);

  CONFIG_Z = true; 
  //Arrancar el eje hacia abajo
  AbajoMotorZ();
}

//////FUNCION PRINCIPAL//////
void MotorCC_Z()
{
  if (EnSeteoZ == 1)
  {
    SeteoZ();
  }
  else{
  SensoresZ();
  MoverZ();
  }
}

//////LECTURA DEL ENCODER//////
void readEncoderZ()
{
  if (Iniciar_EncoderZ == 1)
  {
    int val = digitalRead(encoderZ_A);
    if (digitalRead(encoderZ_B) != val)
    {
      PosicionActualZ++;
    }
    else
    {
      PosicionActualZ--;
    }
  }
}

//////FUNCION MOVER ARRIBA Y ABAJO//////
// Si ya se dio por alcanzado el final de ese lado, el motor no arranca.
// Al mandar el sentido contrario se libera el final del lado anterior.
void ArribaMotorZ(){
  if (FinZ_Arriba){
    PararMotorZ();
    return;
  }
  FinZ_Abajo = false;
  digitalWrite(in2_Z, LOW);
  digitalWrite(in1_Z, HIGH);
  SensoresZ();
}

void AbajoMotorZ(){
  if (FinZ_Abajo){
    PararMotorZ();
    return;
  }
  FinZ_Arriba = false;
  digitalWrite(in1_Z, LOW);
  digitalWrite(in2_Z, HIGH);
  SensoresZ();
}

//////FINAL DE CARRERA FICTICIO//////
// Mira hacia donde esta mandado el motor (por el estado de los pines). Si pasan
// Z_STALL_MS sin que el encoder cambie al menos Z_STALL_PORC % del recorrido, para el
// motor y marca el final de ese lado. La ventana se reinicia cada vez que el eje avanza
// ese minimo, o cuando cambia el sentido, o cuando el motor se detiene.
void SensoresZ(){
  static int8_t dirPrev = 0;
  static unsigned long tRef = 0;
  static int posRef = 0;

  int8_t dirAct = 0;
  bool in1 = digitalRead(in1_Z);
  bool in2 = digitalRead(in2_Z);
  if (in1 == HIGH && in2 == LOW)  dirAct = 1;    // arriba
  if (in1 == LOW  && in2 == HIGH) dirAct = -1;   // abajo

  if (dirAct == 0){                // motor detenido
    dirPrev = 0;
    return;
  }

  int pos;
  noInterrupts();
  pos = PosicionActualZ;
  interrupts();

  if (dirAct != dirPrev){          // arranque o cambio de sentido: nueva ventana
    dirPrev = dirAct;
    tRef = millis();
    posRef = pos;
    return;
  }

  long recorrido = maxZ - minZ;
  long umbral = (EnSeteoZ == 1) ? Z_STALL_PULSOS_SETEO : (recorrido * Z_STALL_PORC) / 100;
  if (umbral < 1) umbral = 1;

  if (labs((long)pos - (long)posRef) >= umbral){   // hubo movimiento: reiniciar ventana
    tRef = millis();
    posRef = pos;
    return;
  }

  if (millis() - tRef >= Z_STALL_MS){              // sin movimiento: llego al final
    PararMotorZ();
    dirPrev = 0;

    if (dirAct > 0) FinZ_Arriba = true;
    else            FinZ_Abajo  = true;

#if Z_RESINCRONIZAR_EN_FIN
    if (EnSeteoZ == 0){            // durante el seteo el origen lo fija SeteoZ()
      noInterrupts();
      PosicionActualZ = (dirAct > 0) ? (int)recorrido : 0;
      interrupts();
    }
#endif
  }
}


//////MOVIMIENTO DEL EJE Z//////
void MoverZ(){
  totalZ = maxZ - minZ;
  posicionZ = (PorcentajeZ * totalZ) / 100;

  if (PosicionActualZ < posicionZ + 5 && posicionZ - 5 < PosicionActualZ){
    PararMotorZ();
    LlegueZ = true  ;
  }

  else if (posicionZ < PosicionActualZ){
    if (FinZ_Abajo){               // final inferior alcanzado: se da por llegado
      PararMotorZ();
      LlegueZ = true;
    }
    else AbajoMotorZ();
  }

  else if (posicionZ > PosicionActualZ){
    if (FinZ_Arriba){              // final superior alcanzado: se da por llegado
      PararMotorZ();
      LlegueZ = true;
    }
    else ArribaMotorZ();
  } 
}



/////////////////////ZONA DE SETEO/////////////////////
// Sin sensores: baja hasta que se atasca (origen = 0), luego sube hasta que se
// atasca (maximo = maxZ). Termina yendo al 80 %.
void SeteoZ(){
  static uint8_t fase = 0;

  if (fase == 0){                  // 1) bajar hasta el tope inferior
    AbajoMotorZ();
    if (FinZ_Abajo){
      noInterrupts();
      PosicionActualZ = 0;
      interrupts();
      minZ = 0;
      fase = 1;
    }
  }
  else {                           // 2) subir hasta el tope superior
    ArribaMotorZ();
    if (FinZ_Arriba){
      maxZ = PosicionActualZ;

      if (maxZ - minZ < Z_STALL_PULSOS_SETEO){   // el eje no se movio: reintentar
        Serial.println("ERR_SETEO_Z");
        fase = 0;
        return;
      }

      EnSeteoZ = 0;
      PorcentajeZ = 80.00;
      fase = 0;
    }
  }
}

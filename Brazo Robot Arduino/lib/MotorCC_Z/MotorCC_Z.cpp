#include <MotorCC_Z.h>

long minZ;
long maxZ;
long posicionZ;
long totalZ;
int PosicionActualZ = 0;  // Contador de pulsos del encoder del eje Z
float PorcentajeZ = 0;      // Almacenar valor del eje Z
long EnSeteoZ = 1;
long Iniciar_EncoderZ = 0;
bool LlegueZ = false;
bool CONFIG_Z = false; 

//////MOVIMIENTO DEL EJE Z//////
void ConfiguracionZ()
{
  pinMode(LED_BUILTIN, OUTPUT);
  // Configurar pines de los drivers TB6600 como salida
  pinMode(in1_Z, OUTPUT);
  pinMode(in2_Z, OUTPUT);

  // Configurar pines de los encoders como entrada
  pinMode(encoderZ_A, INPUT);
  pinMode(encoderZ_B, INPUT);

  // Configurar los sensores ópticos como entrada con pull-up
  pinMode(sensorOptico_Z1, INPUT);
  pinMode(sensorOptico_Z2, INPUT);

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
void ArribaMotorZ(){
  SensoresZ();
  digitalWrite(in1_Z, HIGH);
  digitalWrite(in2_Z, LOW);
}

void AbajoMotorZ(){
  SensoresZ();
  digitalWrite(in1_Z, LOW);
  digitalWrite(in2_Z, HIGH);
}

//////LECTURA SENSORES//////
void SensoresZ(){
  if (digitalRead(sensorOptico_Z1) == HIGH){
    digitalWrite(in1_Z, LOW);
    digitalWrite(in2_Z, LOW);
  }

  if (digitalRead(sensorOptico_Z2) == HIGH){   
    digitalWrite(in1_Z, LOW);
    digitalWrite(in2_Z, LOW);
  }

}


//////MOVIMIENTO DEL EJE Z//////
void MoverZ(){
  totalZ = maxZ - minZ;
  posicionZ = (PorcentajeZ * totalZ) / 100;

  if (PosicionActualZ < posicionZ + 5 && posicionZ - 5 < PosicionActualZ){
    digitalWrite(in1_Z, LOW);
    digitalWrite(in2_Z, LOW);
    LlegueZ = true  ;
  }

  else if (posicionZ < PosicionActualZ){
    AbajoMotorZ();
  }

  else if (posicionZ > PosicionActualZ){
    ArribaMotorZ();
  } 
}



/////////////////////ZONA DE SETEO/////////////////////

void SeteoZ(){
  
  if (digitalRead(sensorOptico_Z1) == HIGH){
    ArribaMotorZ();
    Iniciar_EncoderZ = 1;
    minZ = PosicionActualZ;

   while (digitalRead(sensorOptico_Z1) == HIGH){
      ArribaMotorZ();
    }
  }

  if (digitalRead(sensorOptico_Z2) == HIGH){
    AbajoMotorZ();
    maxZ = PosicionActualZ;
    EnSeteoZ = 0;
    PorcentajeZ = 80.00;
  
    while (digitalRead(sensorOptico_Z2) == HIGH){
      AbajoMotorZ();
    }
  }

}


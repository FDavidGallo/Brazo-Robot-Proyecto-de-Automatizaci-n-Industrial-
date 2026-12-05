#include <MotorPP_X.h>

long minX;
long maxX;
long posicionX;
long totalX;
volatile int PosicionActualX = 0; // Contador de pulsos del encoder del eje X
float PorcentajeX = 0;              // Almacenar valor del eje X
long EnSeteoX = 1;
bool Iniciar_EncoderX = false;
bool LlegueX = false;
bool CONFIG_X = false;
volatile int Estado_Dir = HIGH;

//////CONFIGURACION DEL EJE X//////
void ConfiguracionX()
{
  // Configurar pines de los drivers TB6600 como salida
  pinMode(stepPinX, OUTPUT);
  pinMode(dirPinX, OUTPUT);
  pinMode(enaX, OUTPUT);

  // Configurar pines de los encoders como entrada
  pinMode(encoderX_A, INPUT);
  pinMode(encoderX_B, INPUT);

  // Configurar los sensores ópticos como entrada con pull-up
  pinMode(sensorOptico_X1, INPUT);
  pinMode(sensorOptico_X2, INPUT);

  // Configurar interrupciones para leer los encoders 
  attachInterrupt(digitalPinToInterrupt(encoderX_B), contarPulsosX, CHANGE);

  CONFIG_X = true;

  Estado_Dir = HIGH;
  digitalWrite(dirPinX, Estado_Dir);
  digitalWrite(enaX, LOW);

  pinMode(LED_BUILTIN, OUTPUT); // Configurar el LED integrado como salida
}

//////FUNCION PRINCIPAL//////
void MotorPP_X()
{

  if (EnSeteoX == 1)
  {
    SeteoX();
  }
  else{
  SensoresX();
  MoverX();
  }
  stepMotorX();
}

//////LECTURA ENCODER X//////


void contarPulsosX() {

  if (Iniciar_EncoderX == true ){
    
    if (Estado_Dir == HIGH) {
      PosicionActualX--;
    } else{
      PosicionActualX++;
    }
  }

}


//////GENERACION DE PULSOS//////
void stepMotorX()
{
  digitalWrite(stepPinX, HIGH);
  delayMicroseconds(1000); // Ajustar la velocidad del motor
  digitalWrite(stepPinX, LOW);
  delayMicroseconds(1000); // Ajustar la velocidad del motor
}

//////LECTURA SENSORES//////
void SensoresX()
{
  //Lectura del sensor 1
  if (digitalRead(sensorOptico_X1) == HIGH)
  {
    digitalWrite(enaX, HIGH);
  }

  //Lectura del sensor 2
  if (digitalRead(sensorOptico_X2) == HIGH)
  {
    digitalWrite(enaX, HIGH);
    maxX = PosicionActualX;
  }
}

//////MOVIMIENTO DEL EJE X//////
void MoverX()
{
  //Calculo de la posicion exacta dependiendo el porcentaje seteado
  totalX = maxX - minX;
  posicionX = (PorcentajeX * totalX) / 100;

  //Mover Eje segun su posicion.
  if ( PosicionActualX < posicionX + 5 && posicionX - 5 < PosicionActualX){
    digitalWrite(enaX, HIGH);
    LlegueX = true;
    Apagar_MotorG = false;
  }

  else if (posicionX < PosicionActualX){
    Estado_Dir = HIGH;
    digitalWrite(dirPinX, Estado_Dir);
    digitalWrite(enaX, LOW);
    Apagar_MotorG = true;
  }

  else if (posicionX > PosicionActualX){
    Estado_Dir = LOW;
    digitalWrite(dirPinX, Estado_Dir);
    digitalWrite(enaX, LOW);
    Apagar_MotorG = true;
  }
  
}


/////////////////////ZONA DE SETEO/////////////////////

void SeteoX(){
  //Primer Sensor
 if (digitalRead(sensorOptico_X1) == HIGH){
    Estado_Dir = LOW;
    digitalWrite(dirPinX, Estado_Dir);
    Iniciar_EncoderX = true;
    minX = PosicionActualX;

   while (digitalRead(sensorOptico_X1) == HIGH){
      stepMotorX();
    }

  }

  //Segundo Sensor
  if (digitalRead(sensorOptico_X2) == HIGH){
    Estado_Dir = HIGH;
    digitalWrite(dirPinX, Estado_Dir);
    maxX = PosicionActualX;
    EnSeteoX = 0;
    PorcentajeX = 90.00;  

    while (digitalRead(sensorOptico_X2) == HIGH){
      stepMotorX();
    }
  }
}

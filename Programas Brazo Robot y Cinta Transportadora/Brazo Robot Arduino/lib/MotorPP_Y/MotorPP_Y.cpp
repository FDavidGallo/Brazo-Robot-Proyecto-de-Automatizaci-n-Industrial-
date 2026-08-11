#include <MotorPP_Y.h>

long minY;
long maxY;
long posicionY;
long totalY;
volatile int PosicionActualY = 0; // Contador de pulsos del encoder del eje X
float PorcentajeY = 0;              // Almacenar valor del eje Y
int EnSeteoY = 1;
bool Iniciar_EncoderY = false;
bool LlegueY = false;
bool CONFIG_Y = false;

//////CONFIGURACION DEL EJE X//////
void ConfiguracionY()
{
  // Configurar pines de los drivers TB6600 como salida
  pinMode(stepPinY, OUTPUT);
  pinMode(dirPinY, OUTPUT);
  pinMode(enaY, OUTPUT);

  // Configurar pines de los encoders como entrada
  pinMode(encoderY_A, INPUT);
  pinMode(encoderY_B, INPUT);

  // Configurar los sensores ópticos como entrada con pull-up
  pinMode(sensorOptico_Y1, INPUT);
  pinMode(sensorOptico_Y2, INPUT);

  CONFIG_Y = true;

  //Arrancar el eje hacia el sensor Primero
  digitalWrite(dirPinY, HIGH);
  digitalWrite(enaY, LOW);

  // Configurar interrupciones para leer los encoders 
  attachInterrupt(digitalPinToInterrupt(encoderY_A), contarPulsosY, CHANGE);

}

//////FUNCION PRINCIPAL//////
void MotorPP_Y(){

  if (EnSeteoY == 1){
    SeteoY();
  }
  else{
  SensoresY();
  MoverY();
  stepMotorY();
  }
  
}

//////LECTURA ENCODER//////

void contarPulsosY() {


  if (Iniciar_EncoderY == true ){

    if (digitalRead(encoderY_A) == digitalRead(encoderY_B)) {
      PosicionActualY--;
    } else {
      PosicionActualY++;
    }
  }

}


//////GENERAR PULSOS//////
void stepMotorY()
{
  digitalWrite(stepPinY, HIGH);
  delayMicroseconds(1000); // Ajustar la velocidad del motor
  digitalWrite(stepPinY, LOW);
  delayMicroseconds(1000); // Ajustar la velocidad del motor
}

//////LECTURA DE SENSORES//////
void SensoresY()
{

  if (digitalRead(sensorOptico_Y1) == HIGH)
  {
    digitalWrite(enaY, HIGH);

  }

  if (digitalRead(sensorOptico_Y2) == HIGH){
    digitalWrite(enaY, HIGH);

  }
}

//////MOVIMIENTO DEL EJE Y//////
void MoverY()
{
  totalY = maxY - minY;
  posicionY = (PorcentajeY * totalY) / 100;

  if ( PosicionActualY < posicionY + 5 && posicionY - 5 < PosicionActualY){
    digitalWrite(enaY, HIGH);
    LlegueY = true;
    Apagar_MotorG = false;
  }
  

  else if (posicionY < PosicionActualY){
    digitalWrite(dirPinY,HIGH);
    digitalWrite(enaY, LOW);
    Apagar_MotorG = true;
  }

  else if (posicionY > PosicionActualY){
    digitalWrite(dirPinY, LOW);
    digitalWrite(enaY, LOW);
    Apagar_MotorG = true;
  }
  
}

/////////////////////ZONA DE SETEO/////////////////////

void SeteoY(){
  if (digitalRead(sensorOptico_Y1) == HIGH){
    digitalWrite(dirPinY, LOW);    
    Iniciar_EncoderY = true;
    minY = PosicionActualY;

    while (digitalRead(sensorOptico_Y1) == HIGH){
      stepMotorY();
    }
  }

  if (digitalRead(sensorOptico_Y2) == HIGH){
    digitalWrite(dirPinY, HIGH);
    maxY = PosicionActualY;
    EnSeteoY = 0;
    PorcentajeY = 10.00;

    while (digitalRead(sensorOptico_Y2) == HIGH){
      stepMotorY();
    }
  }

  stepMotorY();
}

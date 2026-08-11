#include "MotorCC_G.h"
#include <PID_v1.h>
#include <RunningMedian.h>

int PosicionActualG = 0;
float PorcentajeG = 0;    // Almacenar valor del eje G
long minG;
long maxG;
long totalG;
long posicionG;
long EnSeteoG = 1;
long Diferencia;
bool LlegueG = false;
bool CONFIG_G = false;
int lectura;
bool logica = false;

// Variable global o estática
unsigned long tiempoDentro = 0;

RunningMedian filtroMediana(50);   // Ventana de 50 

//////CONFIGURACION DEL EJE G//////
void ConfiguracionG()
{
  pinMode(endStop1Pin, INPUT_PULLUP);
  pinMode(endStop2Pin, INPUT_PULLUP);
  pinMode(in1_G, OUTPUT);
  pinMode(in2_G, OUTPUT);
  pinMode(PWM_G, OUTPUT);
  DerechaMotorG(130);

  CONFIG_G = true;
}

//////FUNCION PRINCIPAL//////
void MotorCC_G()
{

  if (EnSeteoG == 1)
  {
    SeteoG();
  }
  else
  {
    SensoresG();
    MoverG();
  }

  Conversor();
}

//////FUNCION MOVER DERECHA E IZQUIERDA//////
void DerechaMotorG(int velocidad)
{
  digitalWrite(in1_G, HIGH);
  digitalWrite(in2_G, LOW);
  analogWrite(PWM_G, velocidad);
}

void IzquierdaMotorG(int velocidad)
{
  digitalWrite(in1_G, LOW);
  digitalWrite(in2_G, HIGH);
  analogWrite(PWM_G, velocidad);
}

//////LECTURA SEÑAL//////

void Conversor()
{
  lectura = analogRead(adcPin);

  filtroMediana.add(lectura);       // Agrega la nueva lectura a la ventana

  // Solo usar la mediana una vez que el buffer tiene suficientes muestras
  if (filtroMediana.getCount() == filtroMediana.getSize()) {
    PosicionActualG = filtroMediana.getMedian();  // Valor filtrado
  }
  else {
    PosicionActualG = lectura;  // Hasta llenar el buffer, usar lectura directa
  }
}


//////LECTURA DE SENSORES//////
void SensoresG()
{
  if (digitalRead(endStop1Pin) == HIGH)
  {
    digitalWrite(in1_G, LOW);
    digitalWrite(in2_G, LOW);
    analogWrite(PWM_G, 0);
  }
  if (digitalRead(endStop2Pin) == HIGH)
  {
    digitalWrite(in1_G, LOW);
    digitalWrite(in2_G, LOW);
    analogWrite(PWM_G, 0);
  }
}


//////MOVIMIENTO DEL EJE G//////
void MoverG(){
  
  totalG = maxG - minG;
  posicionG = minG + (PorcentajeG * totalG) / 100;
  Diferencia = (posicionG - PosicionActualG);

  if (abs(Diferencia) <= 10) {

    if (abs(Diferencia) <= 5) {
    // Frenar motor
    digitalWrite(in1_G, LOW);
    digitalWrite(in2_G, LOW);
    analogWrite(PWM_G, 0);
    }

    if (tiempoDentro == 0) {
      tiempoDentro = millis();   // empezamos a contar
    }

    if (millis() - tiempoDentro >= 2000) {   // 2 segundos dentro del rango
      LlegueG = true;
    }

  } else {

    if (abs(Diferencia) >= 15) {
      tiempoDentro = 0;  // resetear tiempo si se sale del rango
    }

    if (abs(Diferencia) >= 20) {
      LlegueG = false;
    }

    if (LlegueG == false){
        if(Diferencia < 0) //-13
      {
        IzquierdaMotorG(60); //50
      }

      if (Diferencia > 0) //13
      {
        if (Parte < 6){
          DerechaMotorG(65); //50
        }else{
          DerechaMotorG(55); //50}
        }
      }
    }

  }
}


/////////////////////ZONA DE SETEO/////////////////////

void SeteoG()
{

  if (digitalRead(endStop2Pin) == HIGH)
  {
    IzquierdaMotorG(150);
    maxG = PosicionActualG;
    while (digitalRead(endStop2Pin) == HIGH)
    {
      IzquierdaMotorG(200);
    }
  }

  if (digitalRead(endStop1Pin) == HIGH)
  {
    DerechaMotorG(200);
    minG = PosicionActualG;
    EnSeteoG = 0;
    PorcentajeG = 30.00;

    while (digitalRead(endStop1Pin) == HIGH)
    {
      DerechaMotorG(250);
    }
  }

}


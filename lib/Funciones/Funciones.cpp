#include <Funciones.h>
#include <Arduino.h>
#include <EEPROM.h>

EstadoBrazo EstadoActual  = ESPERAR;   //Maquina de estado incializa en el estado ESPERAR.
Programa programas[MAX_PROGRAMAS];     //Definicion de la Estructura

char eje;
char dir;
int num;
bool SetpointG = false;        // variable de logica para el eje G
int programaActual = 0;        // cuál programa estoy enseñando
int Parte = 0;                 // qué parte dentro del programa
int PuntoActual = 0;           // En que punto estoy
bool esperandoSensor = false;  // flag para saber si estoy esperando señal
bool SensorCinta = false;      // flag para saber en que estado esta el sensor de la cinta
bool programaPausado = false;  // flag para saber si el programa esta Pausado
uint8_t TrayectoriasP0;
uint8_t TrayectoriasP1;
uint8_t TrayectoriasP2;
int PorcentajeX_A = 0;
int PorcentajeY_A = 0;
int PorcentajeZ_A = 0;
int PorcentajeG_A = 0;
bool MOVI_G = false;
int PorcentajeG_logica = 500;
bool Apagar_MotorG = false;
bool Borrepunto = true;
unsigned long rearmeHasta = 0;

// limites de recorrido (definidos en cada libreria de motor)
extern long minX, maxX, minY, maxY, minZ, maxZ, minG, maxG;



//////////////////////// QUE FUNCION EJECUTO? ////////////////////////

void FUNCIONES(){

  if (programaPausado == false){

    switch (EstadoActual) {

      case GARRA:
        electrovalvulasGarra();
        EstadoActual = ESPERAR;   // una sola vez: si no, repite el delay(500) en cada vuelta del loop
      break;

      case HOME:
        Home();
      break;

      case MOVER:
      moverEje(eje,dir);
      break;

      case APRENDER:
        aprenderPosicion();
      break;

      case SELECCIONAR:
        seleccionarPrograma();
      break;

      case EJECUTAR:
        ejecutarPrograma();
      break;

      case BORRAR:
        borrarPrograma();
      break;

      case BORRAR_Ult:
        borrarUltimoPunto();
      break;

      case APAGAR_M:
        Apagar_Motores(); 
      break;

      case ESPERAR:
        //Espero Comandos
      break;

    }

  }

}


////////////////////////  FUNCIONES  ////////////////////////

/////MOVER LOS MOTORES/////

void MOTORES(){
 
  if (programaPausado == false){

    if(LlegueY == false) {
      if(CONFIG_Y == false){
        ConfiguracionY();
      }
    MotorPP_Y();
    }

    if(LlegueX == false && EnSeteoY == 0) {
      if(CONFIG_X == false){
        ConfiguracionX();
      }
      MotorPP_X();
    }

    if(LlegueZ == false && EnSeteoX == 0) {
      if(CONFIG_Z == false){
        ConfiguracionZ();
      }
    MotorCC_Z();
    }

    if (EnSeteoZ == 0) {
      if(CONFIG_G == false){
        ConfiguracionG();
      }

      if ( Apagar_MotorG == true || eje == 'Y' || eje == 'X' ) {
        digitalWrite(in1_G, LOW);
        digitalWrite(in2_G, LOW);
        analogWrite(PWM_G, 0);
      }   

      if (eje != 'G' && eje != 'Y' && eje != 'X' && Apagar_MotorG == false ) {
        MotorCC_G();
      }   

    }


  }
}


/////APAGAR EJES LUEGO DE MOVERLOS/////

void Apagar_Motores(){

  if (eje == 'G'){
   // PorcentajeG = (100 * (PosicionActualG - minG)) / totalG;
   PorcentajeG = (100 * (lectura - minG)) / totalG;
    SetpointG = false;
  }

  // logica = true;

  digitalWrite(in1_Z, LOW);
  digitalWrite(in2_Z, LOW);

  eje = '\0';
  dir = '\0';

  EstadoActual = ESPERAR;
}


/////MOVER LOS EJES SCADA/////

void moverEje(char eje, char dir) {
  switch (eje) {
    case 'X':
      if (dir == '+') {
        if (digitalRead(sensorOptico_X2) == LOW){
          Estado_Dir = LOW;
          digitalWrite(dirPinX, Estado_Dir);
          digitalWrite(enaX, LOW);
        }
      } else if (dir == '-') {
        if (digitalRead(sensorOptico_X1) == LOW){   
          Estado_Dir = HIGH;    
          digitalWrite(dirPinX, Estado_Dir);
          digitalWrite(enaX, LOW);
        }
      }
      stepMotorX();
      SensoresX();
      
    break;

    case 'Y':
      if (dir == '+') {
        if (digitalRead(sensorOptico_Y2) == LOW){
          digitalWrite(dirPinY, LOW);
          digitalWrite(enaY, LOW);
        }
      } else if (dir == '-') {
        if (digitalRead(sensorOptico_Y1) == LOW){
          digitalWrite(dirPinY, HIGH);
          digitalWrite(enaY, LOW);
        }
      }
      stepMotorY();
      SensoresY();

    break;

    case 'Z':
      if (dir == '+') {
        if (digitalRead(sensorOptico_Z2) == LOW){
          ArribaMotorZ();

          while (digitalRead(sensorOptico_Z1) == HIGH){
            ArribaMotorZ();
          }     

        }
      } else if (dir == '-') {
        if (digitalRead(sensorOptico_Z1) == LOW){
          AbajoMotorZ();

          while (digitalRead(sensorOptico_Z2) == HIGH){
            AbajoMotorZ();
          }     
        }
      }

      SensoresZ();

    break;

    case 'G':
       if (dir == '+') {
        if (digitalRead(endStop2Pin) == LOW){
          DerechaMotorG(60);

          while (digitalRead(endStop1Pin) == HIGH){
            DerechaMotorG(60);
          }     
        }

      } else if (dir == '-') {
        if (digitalRead(endStop1Pin) == LOW){
        IzquierdaMotorG(60);

          while (digitalRead(endStop2Pin) == HIGH){
           IzquierdaMotorG(60);
          }     
        }
      }

      SensoresG();
      SetpointG = true;
      MOVI_G = true;
    break;
  }
}


/////SELECCIONAR PROGRAMA/////

void seleccionarPrograma() {
  if (num > 0 && num <= MAX_PROGRAMAS) {
    programaActual = (num - 1);
    Serial.print("Programa actual: ");
    Serial.println(programaActual);
  } else {
    Serial.println("Programa inválido!");
  }
  EstadoActual = ESPERAR;
}


/////APRENDER PROGRAMA/////

void aprenderPosicion() {
  Programa &p = programas[programaActual];

  if (programaActual < MAX_PROGRAMAS && 0 <= programaActual){

    if (p.totalPuntos < MAX_PUNTOS) {

      PorcentajeX_A = ((long)PosicionActualX * 1000L) / totalX; 
      PorcentajeY_A = ((long)PosicionActualY * 1000L) / totalY;
      PorcentajeZ_A = ((long)PosicionActualZ * 1000L) / totalZ;


      //Cargar el nuevo punto en el arreglo
      p.puntos[p.totalPuntos].ejeX = PorcentajeX_A;
      p.puntos[p.totalPuntos].ejeY = PorcentajeY_A;
      p.puntos[p.totalPuntos].ejeZ = PorcentajeZ_A;
      p.puntos[p.totalPuntos].accionGarra = estadoGarra;



      if (MOVI_G == true){
      MOVI_G = false;
      Conversor();
      PorcentajeG_A = ((PosicionActualG - minG) * 1000L) / totalG;
      PorcentajeG_logica = PorcentajeG_A;
      }

      p.puntos[p.totalPuntos].ejeG = PorcentajeG_logica;

      // Incrementar contador de puntos
      p.totalPuntos++;
      p.puntosPorParte[p.parteActual - 1]++;

      guardarTrayectoriaIndividual(programaActual, p.totalPuntos);
      guardarProgramaEnEEPROM(programaActual);
      
      Serial.print("Punto guardado en Programa ");
      Serial.print(programaActual);
      Serial.print(". Total puntos: ");
      Serial.println(p.totalPuntos);
      Serial.print("Cantidad de Partes: ");
      Serial.println(p.parteActual);

      Serial.println("9");

    } else {
      Serial.println("Programa lleno!");
    }

  } else {
    Serial.println("Programa inválido!");
  } 

  EstadoActual = ESPERAR;
}


/////EJECUTAR PROGRAMA/////

void ejecutarPrograma() {
  Programa &p = programas[programaActual];

  SensoresZ();

  if (programaActual < MAX_PROGRAMAS && p.totalPuntos > 0) {

    if ( LlegueY == true && LlegueX == true && LlegueZ == true && LlegueG == true ){

      // Si estoy esperando señal, no ejecuto puntos
      if (esperandoSensor == true) {
        if(programaActual == 1) {
          if (SensorCinta == false) { // señal llegó
            esperandoSensor = false;
            Parte++;   // pasar a la siguiente parte
            PuntoActual = 0; // arrancar en el primer punto de esa parte
          } 
        } else {
          if (SensorCinta == true) { // señal llegó
            esperandoSensor = false;
            Parte++;   // pasar a la siguiente parte
            PuntoActual = 0; // arrancar en el primer punto de esa parte
          }
        }   

      } else {
                
        electrovalvulasGarra();

        //En que parte estoy?
        if(Parte < p.parteActual){

          uint8_t puntosDeEstaParte = p.puntosPorParte[Parte];

          // Calcular desde donde empiezan los puntos de esta parte
          uint16_t indiceInicio = 0;
          for (uint8_t i = 0; i < Parte; i++) {
            indiceInicio += p.puntosPorParte[i];
          }

          //En que punto de esa parte estoy?
          if (PuntoActual < puntosDeEstaParte) {

            // índice real dentro del array unidimensional
            uint16_t idx = indiceInicio + PuntoActual;

            // leer el punto
            Punto &pt = p.puntos[idx];

            // Calculo porcentajes
            PorcentajeX = pt.ejeX / 10.0f;
            PorcentajeY = pt.ejeY / 10.0f;
            PorcentajeZ = pt.ejeZ / 10.0f;
            PorcentajeG = pt.ejeG / 10.0f;
            estadoGarra = pt.accionGarra;



            // iniciar movimiento
            LlegueX = false;
            LlegueY = false;
            LlegueZ = false;

            PuntoActual++; // siguiente punto la próxima vez
          } else {

           
            if(p.parteActual == 1){

              Parte++;

            }else{

              if(Parte + 1 == p.parteActual){
                Parte++;
              }else{

                // terminé todos los puntos de la parte actual, ahora debo esperar sensor 
                LlegueX = true;//Podria sacarlo
                LlegueY = true;//Podria sacarlo
                LlegueZ = true;//Podria sacarlo

                esperandoSensor = true;
              }

            }

          }

        }else{
          Serial.println("Programa Finalizado");
          Serial.println("4");
          Parte = 0;
          PuntoActual = 0;
          EstadoActual = ESPERAR;
        }
        
      }

    } 
    
  } else {
  Serial.println("Programa sin trayectorias.");
  EstadoActual = ESPERAR;
  }

} 


////INICIAR VARIABLES DE LA ESTRUCTURA////

void IniciarVariable(){

  for (int i = 0; i < MAX_PROGRAMAS; i++) {
    programas[i].totalPuntos = 0;
    programas[i].parteActual = 1;   // ✅ arranca en 1
    
    for (int j = 0; j < MAX_PARTES; j++) {
      programas[i].puntosPorParte[j] = 0;
    }
  }

}



/////BORRAR PROGRAMA/////

void borrarPrograma() {
  Programa &p = programas[programaActual];

  if (p.totalPuntos == 0) {
    Serial.println("No hay puntos para borrar.");
  } else {

    // Resetear contadores
    p.totalPuntos = 0;
    p.parteActual = 1;

    // Resetear información de cada parte
    for (int j = 0; j < MAX_PARTES; j++) {
      p.puntosPorParte[j] = 0;
    }

    // Borrar todos los puntos (opcional, pero recomendable para limpiar memoria)
    for (int i = 0; i < MAX_PUNTOS; i++) {
      p.puntos[i].ejeX = 0;
      p.puntos[i].ejeY = 0;
      p.puntos[i].ejeZ = 0;
      p.puntos[i].ejeG = 0;
      p.puntos[i].accionGarra = false;
    }

    borrarProgramaDeEEPROM(programaActual);
    guardarTrayectoriaIndividual(programaActual, 0);


    Serial.print("Programa ");
    Serial.print(programaActual);
    Serial.println(" borrado con exito.");
    Serial.println("5");
  }

  EstadoActual = ESPERAR;
}




/////BORRAR ULTIMO PUNTO/////

void borrarUltimoPunto() {
  Programa &p = programas[programaActual];

  if (p.totalPuntos == 0) {
    Serial.println("No hay puntos para borrar.");
  } else {

    // Limpiar el contenido del último punto
    p.puntos[p.totalPuntos - 1].ejeX = 0;
    p.puntos[p.totalPuntos - 1].ejeY = 0;
    p.puntos[p.totalPuntos - 1].ejeZ = 0;
    p.puntos[p.totalPuntos - 1].ejeG = 0;
    p.puntos[p.totalPuntos - 1].accionGarra = false;

    // Decrementar contadores
    if (p.puntosPorParte[p.parteActual - 1] > 0) {
      p.puntosPorParte[p.parteActual - 1]--;
      p.totalPuntos--;
    }

    Parte = 0;
    PuntoActual = 0;

    if (p.puntosPorParte[p.parteActual - 1] == 0){
      if (p.parteActual != 1){
        p.parteActual--;
      }
    }

    // Si el programa quedó sin puntos, reset de estado
    if (p.totalPuntos == 0) {
      p.parteActual = 1;
      // Esto garantiza consistencia total (opcional)
      for (int i = 0; i < MAX_PARTES; i++) {
        p.puntosPorParte[i] = 0;
      }
    }



    guardarProgramaEnEEPROM(programaActual);
    guardarTrayectoriaIndividual(programaActual, p.totalPuntos);

    Serial.print("Punto eliminado. Total puntos restantes: ");
    Serial.println(p.totalPuntos);
    Serial.print("Parte eliminada. Total partes restantes: ");
    Serial.println(p.parteActual);

    Serial.println("7");
  }

  EstadoActual = ESPERAR;
}


/////GUARDAR PROGRAMAS EN MEMORIA EEPROM/////


void guardarProgramaEnEEPROM(uint8_t indice) {
  if (indice >= MAX_PROGRAMAS) return;

  int baseAddr = EEPROM_OFFSET_PROG(indice);

  // Guardar la estructura completa
  EEPROM.put(baseAddr, programas[indice]);

  // Activar flag de validez
  EEPROM.write(EEPROM_FLAG_BASE + indice, PROG_VALIDO);
}

void borrarProgramaDeEEPROM(uint8_t indice) {
  if (indice >= MAX_PROGRAMAS) return;

  // Marcar programa como inválido
  EEPROM.write(EEPROM_FLAG_BASE + indice, PROG_INVALIDO);
}

void cargarProgramasDesdeEEPROM() {
  for (uint8_t i = 0; i < MAX_PROGRAMAS; i++) {
    uint8_t flag = EEPROM.read(EEPROM_FLAG_BASE + i);

    if (flag == PROG_VALIDO) {
      int baseAddr = EEPROM_OFFSET_PROG(i);
      EEPROM.get(baseAddr, programas[i]);
    } else {
      // Si no hay programa válido, limpiar estructura
     programas[i].totalPuntos = 0;
     programas[i].parteActual = 1;
      for (uint8_t j = 0; j < MAX_PARTES; j++) {
        programas[i].puntosPorParte[j] = 0;
      }
    }
  }
}



/////GUARDAR CANTIDAD DE TRAYECTORIAS EN MEMORIA EEPROM/////

// Función para guardar una variable específica
void guardarTrayectoriaIndividual(int programa, uint8_t valor) {    

    switch(programa) {
        case 0:
            TrayectoriasP0 = valor;
            EEPROM.write(DIR_TRAYECTORIASP0, valor);
            break;
        case 1:
            TrayectoriasP1 = valor;
            EEPROM.write(DIR_TRAYECTORIASP1, valor);
            break;
        case 2:
            TrayectoriasP2 = valor;
            EEPROM.write(DIR_TRAYECTORIASP2, valor);
            break;
    }
}



// Función para cargar las variables desde EEPROM
void cargarTrayectoriasEEPROM() {
  TrayectoriasP0 = EEPROM.read(DIR_TRAYECTORIASP0);
  TrayectoriasP1 = EEPROM.read(DIR_TRAYECTORIASP1);
  TrayectoriasP2 = EEPROM.read(DIR_TRAYECTORIASP2);

  // Las variables ya están cargadas y disponibles para usar
  Serial.print("P1_"); Serial.println(TrayectoriasP0);
  Serial.print("P2_"); Serial.println(TrayectoriasP1);
  Serial.print("P3_"); Serial.println(TrayectoriasP2);
}


/////DESPLAZAMIENTO HACIA EL ORIGEN/////

void Home(){
  PorcentajeX = 60.00;
  PorcentajeY = 40.00;
  PorcentajeZ = 0.00;
  PorcentajeG = 50.00;

  PorcentajeG_logica = 500;

  LlegueX = false;
  LlegueY = false;
  LlegueZ = false;

  Serial.println("23");

  EstadoActual = ESPERAR;

}




/////IR A UNA POSICION (X=..;Y=..;Z=..;G=.. en % de 0 a 100)/////

void irAPosicion(const String &cmd){
  float vx = -1, vy = -1, vz = -1, vg = -1;
  bool alguno = false;
  int ini = 0;

  while (ini < (int)cmd.length()) {
    int fin = cmd.indexOf(';', ini);
    if (fin < 0) fin = cmd.length();
    String tok = cmd.substring(ini, fin);
    tok.trim();

    if (tok.length() >= 3 && tok.charAt(1) == '=') {
      float v = tok.substring(2).toFloat();
      if (v < 0) v = 0;
      if (v > 100) v = 100;
      switch (toupper(tok.charAt(0))) {
        case 'X': vx = v; alguno = true; break;
        case 'Y': vy = v; alguno = true; break;
        case 'Z': vz = v; alguno = true; break;
        case 'G': vg = v; alguno = true; break;
      }
    }
    ini = fin + 1;
  }

  if (!alguno) {
    Serial.println("ERR_GOTO");
    return;
  }

  // Mismo mecanismo que Home(): se cargan los porcentajes y se reactiva cada eje.
  if (vx >= 0) { PorcentajeX = vx; LlegueX = false; }
  if (vy >= 0) { PorcentajeY = vy; LlegueY = false; }
  if (vz >= 0) { PorcentajeZ = vz; LlegueZ = false; }
  if (vg >= 0) { PorcentajeG = vg; PorcentajeG_logica = (int)(vg * 10.0f); LlegueG = false; }

  // un jog anterior dejaria 'eje' cargado y apagaria el motor G
  eje = '\0';
  dir = '\0';
  EstadoActual = ESPERAR;

  Serial.println("GOTO_OK");
}


/////REARME DESPUES DE UN FINAL DE CARRERA/////

void rearmar(){
  eje = '\0';
  dir = '\0';
  EstadoActual = ESPERAR;       // descarta ordenes que hubieran quedado pendientes
  digitalWrite(in1_Z, LOW);
  digitalWrite(in2_Z, LOW);
  programaPausado = false;
  rearmeHasta = millis() + REARME_GRACIA_MS;  // tiempo para alejar el eje del final de carrera
  Serial.println("REARMADO");
}


/////ESTADO PARA NODE-RED (POS y GARRA)/////

static int pct100(long valor, long minimo, long maximo){
  long total = maximo - minimo;
  if (total == 0) return 0;
  long p = ((valor - minimo) * 100L + (total > 0 ? total / 2 : -total / 2)) / total;
  if (p < 0) p = 0;
  if (p > 100) p = 100;
  return (int)p;
}

void EnviarEstado(){
  static unsigned long tPos = 0;
  static unsigned long tGarra = 0;
  unsigned long t = millis();

  // hasta que no termine el seteo no hay recorrido calculado
  if (EnSeteoX != 0 || EnSeteoY != 0 || EnSeteoZ != 0 || EnSeteoG != 0) return;

  if (t - tPos >= 200) {
    tPos = t;
    // X, Y y Z se comparan contra el encoder igual que MoverX/MoverY/MoverZ (desde 0)
    int x = pct100((long)PosicionActualX, 0, maxX - minX);
    int y = pct100((long)PosicionActualY, 0, maxY - minY);
    int z = pct100((long)PosicionActualZ, 0, maxZ - minZ);
    int g = pct100((long)PosicionActualG, minG, maxG);
    Serial.print("POS,X:");  Serial.print(x);
    Serial.print(",Y:");     Serial.print(y);
    Serial.print(",Z:");     Serial.print(z);
    Serial.print(",G:");     Serial.println(g);
  }

  if (t - tGarra >= 2000) {   // refresco; el cambio de estado se informa al instante en electrovalvulasGarra()
    tGarra = t;
    Serial.println(garraAplicada ? "GARRA,CERRADA" : "GARRA,ABIERTA");
  }
}

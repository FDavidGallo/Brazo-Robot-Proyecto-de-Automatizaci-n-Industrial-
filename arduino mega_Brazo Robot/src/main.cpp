#include <Arduino.h>
#include <MotorPP_X.h>
#include <MotorPP_Y.h>
#include <MotorCC_Z.h>
#include <MotorCC_G.h>
#include <Comunicacion.h>
#include <Electrovalvulas.h>
#include <Funciones.h>
#include <EEPROM.h>
#include <Seguridad.h>

void setup()
{
 Serial.begin(115200);
 Serial.setTimeout(50);          // readStringUntil no debe bloquear 1 s si falta el salto de linea
 IniciarVariable();             // Inicializar variables de los Programas.
 ConfiguracionElecG();          // Configuracion de las Electrovalvulas
 Config_FC();                   // Configuracion de los finales de carrera.
 cargarProgramasDesdeEEPROM();  // Cargar los programas guardados en la EEPROM.
}

void loop()
{
  Com_Serial(); // Funcion para la recepcion y envio de datos.
  FUNCIONES();  // Maquina de Estados, llama a todas las funciones.
  MOTORES();    // Funcion que configura y mueve los motores.
  SEGURIDAD();  // Funcion que esta leyendo los finales de carreras.
  EnviarEstado(); // POS y GARRA para Node-RED (cada 200 ms / 2 s)
}

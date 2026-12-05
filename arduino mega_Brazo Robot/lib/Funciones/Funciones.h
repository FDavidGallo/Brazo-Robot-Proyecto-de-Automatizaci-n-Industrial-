#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <../MotorPP_X/MotorPP_X.h>
#include <../MotorPP_Y/MotorPP_Y.h>
#include <../MotorCC_Z/MotorCC_Z.h>
#include <../MotorCC_G/MotorCC_G.h>
#include <../Electrovalvulas/Electrovalvulas.h>
#include <../Comunicacion/Comunicacion.h>


enum EstadoBrazo { GARRA, HOME, MOVER, APRENDER, SELECCIONAR, EJECUTAR, BORRAR, BORRAR_Ult, ESPERAR, APAGAR_M};
extern EstadoBrazo EstadoActual;

extern char eje;
extern char dir;
extern int num;
extern int PuntoActual;
extern int Parte;
extern unsigned long ahora;
extern bool SetpointG;
extern bool programaPausado;
extern int PorcentajeX_A;
extern int PorcentajeY_A;
extern int PorcentajeZ_A;
extern int PorcentajeG_A;
extern bool MOVI_X;
extern bool MOVI_Y;
extern bool MOVI_Z;
extern bool MOVI_G;
extern int PorcentajeX_logica;
extern int PorcentajeY_logica;
extern int PorcentajeZ_logica;
extern int PorcentajeG_logica;
extern bool Apagar_MotorG;
extern bool Borrepunto;
extern unsigned long rearmeHasta;   // hasta cuando SEGURIDAD() ignora los finales de carrera tras REARME
#define REARME_GRACIA_MS 8000UL  // ventana para sacar el eje del final de carrera con jog


// Direcciones EEPROM para las trayectorias
#define DIR_TRAYECTORIASP0 3000
#define DIR_TRAYECTORIASP1 3010
#define DIR_TRAYECTORIASP2 3020

// Variables globales
extern uint8_t TrayectoriasP0;
extern uint8_t TrayectoriasP1;
extern uint8_t TrayectoriasP2;

// ---- Definición de direcciones base ----
#define EEPROM_FLAG_BASE      0      // Desde aquí guardamos los 3 flags
#define EEPROM_DATA_BASE      3      // Desde aquí empiezan los datos de programas

// Calcular posición de cada programa
#define EEPROM_OFFSET_PROG(i) (EEPROM_DATA_BASE + (i) * sizeof(Programa))

// Valor que indica "programa válido"
#define PROG_VALIDO 0xA5
#define PROG_INVALIDO 0x00

#define MAX_PROGRAMAS 3     // Hasta 3 Programas.
#define MAX_PARTES    20    // Hasta 20 partes por programa.
#define MAX_PUNTOS    100   // Hasta 100 puntos por programa.

struct Punto {
  int ejeX;
  int ejeY;
  int ejeZ;
  int ejeG;
  bool accionGarra;  // true = cerrar, false = abrir
};

struct Programa {
  Punto puntos[MAX_PUNTOS];             // hasta 50 puntos
  uint8_t totalPuntos;                  // puntos cargados en total
  uint8_t parteActual;                  // parte en la que estoy
  uint8_t puntosPorParte[MAX_PARTES];   // cantidad de puntos en cada parte
};

extern Programa programas[MAX_PROGRAMAS];
extern int programaActual;   // cuál programa estoy enseñando
extern int ParteActual;      // qué parte dentro del programa
extern bool esperandoSensor; // flag para saber si estoy esperando señal
extern bool SensorCinta;


void seleccionarPrograma();
void aprenderPosicion();
void ejecutarPrograma();
void borrarPrograma();
void borrarUltimoPunto();
void FUNCIONES();
void moverEje(char eje, char dir);
void MOTORES();
void Apagar_Motores();
void IniciarVariable();
void Home();
void guardarProgramaEnEEPROM(uint8_t indice);
void borrarProgramaDeEEPROM(uint8_t indice);
void cargarProgramasDesdeEEPROM();
void guardarTrayectoriaIndividual(int programa, uint8_t valor);
void cargarTrayectoriasEEPROM();
void irAPosicion(const String &cmd);   // X=..;Y=..;Z=..;G=..
void rearmar();                         // sale de programaPausado (final de carrera)


#endif
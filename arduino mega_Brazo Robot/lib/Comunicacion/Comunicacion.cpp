#include <Comunicacion.h>

bool trayectorias = true;

// Comandos que se aceptan aunque el programa este pausado (final de carrera, BE, BP).
// Todo lo demas se rechaza con "ERR_PAUSADO" para que no quede una orden vieja
// esperando y se ejecute sola al rearmar.
static bool permitidoEnPausa(const String &c)
{
  return c == "REARME" || c.startsWith("RUN") || c == "BE" || c == "BP" || c == "ND" ||
         c.startsWith("SC_A") || c.startsWith("SC_D");
}

//////////////// RECEPCION Y ENVIO DE DATOS /////////////////

void Com_Serial()
{

  /////// SE SETEARON LO EJES YA? ///////

  if (EnSeteoX == 0 && EnSeteoY == 0 && EnSeteoZ == 0 && EnSeteoG == 0)
  {

    /////// ENVIAR N° TRAYECTORIAS //////
    if (trayectorias == true)
    {
      cargarTrayectoriasEEPROM();
      trayectorias = false;
    }

    /////// LLEGO ALGO AL SERIAL? ///////
    if (Serial.available())
    {
      String comando = Serial.readStringUntil('\n');
      comando.trim();
      if (comando.length() == 0) return;

      /////// PROGRAMA PAUSADO: solo se aceptan REARME / RUN / BE / BP / ND ///////
      if (programaPausado == true && !permitidoEnPausa(comando))
      {
        Serial.println("ERR_PAUSADO");
        return;
      }

      /////// REARME TRAS FINAL DE CARRERA (lo manda el PLC, CMD_REARME = 8) ///////
      if (comando == "REARME")
      {
        rearmar();
        return;
      }

      /////// IR A POSICION: X=..;Y=..;Z=..;G=..  (0 a 100 %, cualquier subconjunto) ///////
      if (comando.length() >= 3 && comando.charAt(1) == '=')
      {
        irAPosicion(comando);
        return;
      }

      /////// GARRA //////

      if (comando.equals("G_C"))
      {
        estadoGarra = true; // Cerrar garra
        EstadoActual = GARRA;
      }

      if (comando.equals("G_A"))
      {
        estadoGarra = false; // Abrir garra
        EstadoActual = GARRA;
      }

      ///////MOVER EJES SCADA//////

      if (comando == "ND")
      {
        if (SetpointG == true)
        {
          Conversor();
        }
        EstadoActual = APAGAR_M;
      }

      if (comando.equals("X+") || comando.equals("X-") || comando.equals("Y+") || comando.equals("Y-") || comando.equals("Z+") || comando.equals("Z-") || comando.equals("G+") || comando.equals("G-"))
      {
        eje = comando.charAt(0); // Primer caracter = eje
        dir = comando.charAt(1); // Segundo caracter = dirección
        EstadoActual = MOVER;
      }

      /////FUNCIONES APRENDIZAJE/////

      if (comando.startsWith("P"))
      {
        num = comando.substring(1).toInt();
        EstadoActual = SELECCIONAR;
      }

      if (comando == "SAVE")
      {
        EstadoActual = APRENDER;
      }

      if (comando.startsWith("RUN"))
      {
        if (programaPausado == true)
        {
          programaPausado = false;
        }
        else
        {
          EstadoActual = EJECUTAR;
        }
      }

      /////PARADA DE EMERGENCIA Y PULSADOR PARADA/////

      if (comando.equals("BE") || comando.equals("BP"))
      {
        programaPausado = true;
        Serial.println("Programa pausado");
      }

      /////ESTADO SENSOR CINTA/////

      if (comando.startsWith("SC_A"))
      {
        SensorCinta = true;
        Serial.println("Sensor cinta activado");
      }

      if (comando.startsWith("SC_D"))
      {
        SensorCinta = false;
        Serial.println("Sensor cinta desactivado");
      }

      /////BORRAR PROGRAMA/////
      if (comando.startsWith("DEL"))
      {
        EstadoActual = BORRAR;
      }

      /////BORRAR ULTIMA TRAYECTORIA/////
      if (comando.startsWith("BU_T"))
      {
        EstadoActual = BORRAR_Ult;
      }

      /////ESPERAR SEÑAL (cambio de parte)/////
      if (comando.equals("E_S"))
      {
        programas[programaActual].parteActual++;
      }

      /////HOME/////
      if (comando.startsWith("H"))
      {
        EstadoActual = HOME;
      }

    }
  }
}

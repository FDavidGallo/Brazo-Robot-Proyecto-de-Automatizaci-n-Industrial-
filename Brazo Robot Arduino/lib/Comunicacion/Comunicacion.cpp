#include <Comunicacion.h>

bool trayectorias = true;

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

      /////MOVER A COORDENADA EXACTA (ej: "X=0;Y=12;Z=50;G=30")/////
      // Se puede mandar uno o varios ejes juntos, separados por ';'.
      // El valor es un porcentaje de 0 a 100 (misma escala que usa
      // internamente el firmware para X,Y,Z,G).

      if (comando.indexOf('=') != -1)
      {
        int idx;

        idx = comando.indexOf("X=");
        if (idx != -1)
        {
          int fin = comando.indexOf(';', idx);
          String valor = (fin == -1) ? comando.substring(idx + 2) : comando.substring(idx + 2, fin);
          PorcentajeX = constrain(valor.toFloat(), 0, 100);
          LlegueX = false;
          eje = '\0'; // Anular jog previo para no bloquear al eje G
        }

        idx = comando.indexOf("Y=");
        if (idx != -1)
        {
          int fin = comando.indexOf(';', idx);
          String valor = (fin == -1) ? comando.substring(idx + 2) : comando.substring(idx + 2, fin);
          PorcentajeY = constrain(valor.toFloat(), 0, 100);
          LlegueY = false;
          eje = '\0';
        }

        idx = comando.indexOf("Z=");
        if (idx != -1)
        {
          int fin = comando.indexOf(';', idx);
          String valor = (fin == -1) ? comando.substring(idx + 2) : comando.substring(idx + 2, fin);
          PorcentajeZ = constrain(valor.toFloat(), 0, 100);
          LlegueZ = false;
        }

        idx = comando.indexOf("G=");
        if (idx != -1)
        {
          int fin = comando.indexOf(';', idx);
          String valor = (fin == -1) ? comando.substring(idx + 2) : comando.substring(idx + 2, fin);
          PorcentajeG = constrain(valor.toFloat(), 0, 100);
          SetpointG = true;
        }

        Serial.println("Coordenada recibida, moviendo ejes...");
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
        Serial.println("⚠️ Programa pausado");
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
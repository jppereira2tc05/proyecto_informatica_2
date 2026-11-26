/* ============================================================================
 * INFORME TP N.º 9 - CÁLCULO NUMÉRICO EN PROYECTO FINAL (SISTEMA DOMÓTICO)
 * ============================================================================
 * 1. Problema a resolver:
 *    En el sistema domótico, la detección de movimiento mediante el sensor PIR
 *    se expresa de forma discreta/binaria (0/1) y puede verse afectada por
 *    fluctuaciones puntuales o ráfagas cortas de activación. Se busca obtener
 *    una medida suavizada y progresiva de la actividad/detección del PIR a lo
 *    largo de una ventana de muestras recientes para analizar su tendencia sin
 *    reaccionar de forma brusca a un único instante.
 *
 * 2. Método seleccionado y fundamento teórico:
 *    Se seleccionó el filtrado numérico por Media Móvil (ventana deslizante de
 *    longitud N = 8). Dado un conjunto de muestras discretas x[k], el método
 *    calcula el promedio aritmético de las últimas N observaciones:
 *      y[k] = (1 / N) * sum_{i=0}^{N-1} x[k - i]
 *    Ventajas: implementación sencilla en C++, bajo costo de cómputo y memoria
 *    estática acotada (ideal para Arduino Nano), y suavizado de variaciones
 *    rápidas.
 *    Limitaciones: introduce un leve retardo de respuesta proporcional a N y
 *    asigna igual peso a todas las muestras dentro de la ventana.
 *
 * 3. Código definitivo para implementar en el Proyecto Final:
 *    Implementado en la clase SistemaDomotica mediante los métodos
 *    calcularMediaMovil() y getMediaMovilPIR(), actualizando el historial en
 *    actualizar() y reportando PIR_AVG en enviarReporteSerial().
 *
 * 4. Conclusiones y validación:
 *    El método se integra de forma limpia con la máquina de estados y el envío
 *    periódico por puerto serie. Al activar o desactivar la señal del PIR, el
 *    valor de PIR_AVG evoluciona de forma gradual entre 0.0 y 100.0 según la
 *    proporción de muestras activas en la ventana, permitiendo validar el
 *    funcionamiento numérico en tiempo real.
 * ============================================================================ */

#include "DomoticaControl.h"

// Instanciación del objeto del sistema domótico mapeando los pines:
// Parámetros: (Pin Botón Armar, Pin PIR, Pin Buzzer, Pin LED_R, Pin LED_G, Pin LED_B, Lum1, Lum2, Lum3, Lum4)
SistemaDomotica casa(2, 3, 4, 5, 6, 7, 8, 9, 10, 11);

void setup() {
  // Inicializamos comunicación serial a 115200 baudios (tal como lo probamos)
  Serial.begin(115200);
  
  // Inicializamos los pines y estados del sistema
  casa.inicializar();
}

void loop() {
  // 1. Ejecutamos la actualización continua de la máquina de estados y sensores
  casa.actualizar();

  // 2. Procesamiento de comandos entrantes desde Processing vía Puerto Serie
  if (Serial.available() > 0) {
    char comando = Serial.read();

    // Protocolo simple de comandos para las 4 luminarias:
    // '1' a '4' encienden las luminarias respectivamente.
    // 'q', 'w', 'e', 'r' apagan las luminarias 1, 2, 3 y 4 respectivamente.
    switch (comando) {
      case '1': casa.setLuminaria(0, true);  break;
      case 'q': casa.setLuminaria(0, false); break;
      
      case '2': casa.setLuminaria(1, true);  break;
      case 'w': casa.setLuminaria(1, false); break;
      
      case '3': casa.setLuminaria(2, true);  break;
      case 'e': casa.setLuminaria(2, false); break;
      
      case '4': casa.setLuminaria(3, true);  break;
      case 'r': casa.setLuminaria(3, false); break;
    }
  }
}
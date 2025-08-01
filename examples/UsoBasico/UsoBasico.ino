/*
 * Ejemplo de Uso Básico para la librería manejo_botones
 * 
 * Este sketch demuestra cómo inicializar y leer varios botones,
 * detectando pulsaciones cortas, largas y eventos de mantenimiento.
 */

#include <Arduino.h>
#include "manejo_botones.h"

// 1. Definición de Pines
const uint8_t PIN_UP    = 6;
const uint8_t PIN_DOWN  = 3;
const uint8_t PIN_ENTER = 10;

// 2. Creación de los Objetos Botón
// Botón UP: Usa los valores por defecto (50ms debounce, 2000ms pulsación larga).
Button botonUp(PIN_UP, "Subir");

// Botón DOWN: También usa los valores por defecto.
Button botonDown(PIN_DOWN, "Bajar");

// Botón ENTER: Personalizamos los tiempos (70ms debounce, 1.5s pulsación larga).
Button botonEnter(PIN_ENTER, "Enter", 70, 1500);

void setup() {
  Serial.begin(9600);
  while (!Serial);

  // 3. Inicialización de los Botones
  botonUp.begin();
  botonDown.begin();
  botonEnter.begin();

  Serial.println(F("Ejemplo de Libreria manejo_botones"));
  Serial.println(F("Interactua con los botones..."));
}

void loop() {
  // 4. Lectura Constante de los Botones
  botonUp.read();
  botonDown.read();
  botonEnter.read();

  // 5. Procesamiento de Eventos
  if (botonUp.shortPress()) {
    Serial.print(F("Accion: Mover cursor ARRIBA. (Boton: "));
    Serial.print(botonUp.getName());
    Serial.println(F(")"));
  }

  if (botonDown.longPress()) {
    Serial.print(F("Accion: Ir al final del menu. (Boton: "));
    Serial.print(botonDown.getName());
    Serial.print(F(", Duracion: "));
    Serial.print(botonDown.lastPressDuration());
    Serial.println(F("ms)"));
  }

  if (botonEnter.shortPress()) {
    Serial.print(F("Accion: Confirmar seleccion. (Boton: "));
    Serial.print(botonEnter.getName());
    Serial.println(F(")"));
  }

  if (botonEnter.heldFor(1500)) {
    Serial.println(F(">>> EVENTO: Enter mantenido por 1.5 segundos! <<<"));
  }
  
  delay(20); // Pequeña pausa para estabilizar el loop
}


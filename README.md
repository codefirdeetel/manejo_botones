# Librería `manejo_botones` para Arduino

Una librería sencilla, robusta y sin dependencias para gestionar botones en proyectos de Arduino. Se encarga del anti-rebote (debounce) y permite detectar fácilmente pulsaciones cortas, largas y eventos de mantenimiento por tiempo.

## Características

- **Anti-rebote (Debounce):** Filtra el ruido eléctrico para evitar falsas pulsaciones.
- **Pulsación Corta (`shortPress`):** Detecta un "clic" normal.
- **Pulsación Larga (`longPress`):** Detecta cuando un botón se mantiene presionado por un tiempo definido y luego se suelta.
- **Estado Actual (`isPressed`):** Verifica si un botón está presionado en tiempo real.
- **Eventos por Tiempo (`heldFor`):** Dispara eventos únicos cuando un botón se mantiene presionado por duraciones específicas (ej. 2s, 4s), sin necesidad de soltarlo.
- **Personalizable:** Puedes configurar los tiempos de debounce y de pulsación larga para cada botón de forma independiente.
- **Ligera:** No tiene dependencias externas y usa un mínimo de memoria.

## Instalación

1.  Descarga el contenido de esta librería.
2.  Copia la carpeta `manejo_botones` completa dentro del directorio `lib` de tu proyecto de PlatformIO o en la carpeta `libraries` de tu instalación de Arduino IDE.
3.  Añade `#include "manejo_botones.h"` al principio de tu archivo `.ino` o `.cpp`.

## Uso Básico

Este es un ejemplo completo que muestra cómo usar las funciones principales.

```cpp
#include <Arduino.h>
#include "manejo_botones.h"

// 1. Define los pines
const uint8_t PIN_SUBIR = 6;
const uint8_t PIN_ENTER = 10;

// 2. Crea los objetos Button
// Botón con valores por defecto (50ms debounce, 2s pulsación larga)
Button botonSubir(PIN_SUBIR, "Subir");

// Botón con valores personalizados (70ms debounce, 1.5s pulsación larga)
Button botonEnter(PIN_ENTER, "Enter", 70, 1500);

void setup() {
  Serial.begin(9600);

  // 3. Inicializa los botones
  botonSubir.begin();
  botonEnter.begin();

  Serial.println("Libreria de botones lista.");
}

void loop() {
  // 4. Lee el estado de los botones en cada ciclo
  botonSubir.read();
  botonEnter.read();

  // 5. Procesa los eventos
  if (botonSubir.shortPress()) {
    Serial.println("Accion: Mover cursor ARRIBA.");
  }

  if (botonEnter.longPress()) {
    Serial.print("Accion: Opcion especial de Enter. (Duracion: ");
    Serial.print(botonEnter.lastPressDuration());
    Serial.println("ms)");
  }

  if (botonEnter.heldFor(1000)) {
    Serial.println("-> Enter mantenido por 1 segundo...");
  }
}
```

## Referencia de la API (Funciones Públicas)

`Button(pin, nombre, [debounce_ms], [longpress_ms])`
> Constructor. Crea un objeto botón. Los tiempos son opcionales.

`void begin()`
> Inicializa el pin del botón como `INPUT_PULLUP`. Debe llamarse en `setup()`.

`void read()`
> Lee el estado del botón. **Debe llamarse en cada ciclo del `loop()`** para que la librería funcione.

`bool shortPress()`
> Devuelve `true` una sola vez cuando se detecta y suelta una pulsación corta.

`bool longPress()`
> Devuelve `true` una sola vez cuando se detecta y suelta una pulsación larga.

`bool isPressed()`
> Devuelve `true` continuamente mientras el botón esté físicamente presionado.

`bool heldFor(unsigned long duracion_ms)`
> Devuelve `true` una sola vez por pulsación cuando el botón alcanza la `duracion_ms` especificada sin ser soltado.

`unsigned long heldDuration()`
> Devuelve el tiempo en milisegundos que el botón lleva presionado. Es `0` si no está presionado.

`unsigned long lastPressDuration()`
> Devuelve la duración total de la última pulsación completada (corta o larga).

`const char* getName()`
> Devuelve el nombre asignado al botón en el constructor.

## Licencia

Este proyecto está bajo la Licencia MIT.
#ifndef MANEJO_BOTONES_H
#define MANEJO_BOTONES_H

#include <Arduino.h>

class Button {
public:
    // Constructor: Especifica el pin, su nombre, y opcionalmente tiempos de debounce y pulsación larga.
    Button(uint8_t pin, const char* name, unsigned long debounceDelay = 50, unsigned long longPressDuration = 2000);

    // Inicializa el pin del botón. Debe llamarse en setup().
    void begin();

    // Lee el estado del botón. Debe llamarse repetidamente en loop().
    void read();

    // Devuelve true si el botón acaba de ser presionado (pulsación corta).
    // El estado se consume (resetea) después de esta llamada.
    bool shortPress();

    // Devuelve true si el botón acaba de ser liberado después de una pulsación larga.
    // El estado se consume (resetea) después de esta llamada.
    bool longPress();

    // Devuelve true si el botón está actualmente presionado.
    bool isPressed();

    // Devuelve la duración en milisegundos que el botón ha estado presionado.
    // Devuelve 0 si no está presionado.
    unsigned long heldDuration();

    // Devuelve la duración de la última pulsación completa (corta o larga).
    // El valor es válido justo después de que shortPress() o longPress() devuelvan true.
    unsigned long lastPressDuration();

    // Devuelve el nombre del botón.
    const char* getName() const;

    // Devuelve true UNA SOLA VEZ por pulsación cuando se alcanza la duración especificada.
    // Ideal para eventos de mantenimiento que no deben repetirse.
    bool heldFor(unsigned long duration);

private:
    const uint8_t _pin;              // Pin donde está conectado el botón.
    const char* _name;               // Nombre del botón para identificación.
    const unsigned long _debounceDelay; // Tiempo de debounce en ms.
    const unsigned long _longPressDuration; // Tiempo para considerar una pulsación larga en ms.

    int _currentState;               // Estado actual estable del botón (después de debounce).
    int _lastFlickerState;           // Último estado leído (para debounce).
    unsigned long _lastDebounceTime; // Momento del último cambio de estado.

    bool _pressed;                   // True si el botón está actualmente presionado.
    unsigned long _pressStartTime;   // Momento en que se presionó el botón.

    bool _shortPressDetected;        // Flag para pulsación corta.
    bool _longPressDetected;         // Flag para pulsación larga.
    unsigned long _lastPressDuration; // Duración de la última pulsación completa.

    // Variable para hacer seguimiento del último evento 'heldFor' reportado en la pulsación actual.
    unsigned long _lastHeldForReported;
};

#endif // MANEJO_BOTONES_H
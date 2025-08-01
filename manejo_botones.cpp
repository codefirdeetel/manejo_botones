#include "manejo_botones.h"

// Constructor
Button::Button(uint8_t pin, const char* name, unsigned long debounceDelay, unsigned long longPressDuration)
    : _pin(pin),
      _name(name),
      _debounceDelay(debounceDelay),
      _longPressDuration(longPressDuration),
      _currentState(HIGH),
      _lastFlickerState(HIGH),
      _lastDebounceTime(0),
      _pressed(false),
      _pressStartTime(0),
      _shortPressDetected(false),
      _longPressDetected(false),
      _lastPressDuration(0),
      _lastHeldForReported(0) {
    // El cuerpo del constructor está vacío, la inicialización se hace en la lista de inicializadores.
}

// Inicialización del pin
void Button::begin() {
    pinMode(_pin, INPUT_PULLUP);
    _currentState = digitalRead(_pin); // Leer estado inicial para evitar falsos positivos al inicio
    _lastFlickerState = _currentState;
}

// Lectura del estado del botón (debounce y detección de eventos)
void Button::read() {
    int reading = digitalRead(_pin);

    // Si el estado leído es diferente al último estado leído, reseteamos el temporizador de debounce.
    if (reading != _lastFlickerState) {
        _lastDebounceTime = millis();
    }
    _lastFlickerState = reading;

    // Si ha pasado suficiente tiempo desde el último rebote...
    if ((millis() - _lastDebounceTime) > _debounceDelay) {
        // Si el estado ha cambiado de forma estable...
        if (reading != _currentState) {
            _currentState = reading;

            // --- Detección de flanco de bajada (botón presionado) ---
            if (_currentState == LOW) {
                _pressed = true;
                _pressStartTime = millis();
                // Reseteamos los flags de detección para esta nueva pulsación
                _shortPressDetected = false;
                _longPressDetected = false;
                // Reseteamos el seguimiento de 'heldFor' para la nueva pulsación.
                _lastHeldForReported = 0;
            } 
            // --- Detección de flanco de subida (botón liberado) ---
            else { // _currentState == HIGH
                _pressed = false;
                _lastPressDuration = millis() - _pressStartTime;

                // Comprobamos si fue una pulsación corta o larga
                if (_lastPressDuration < _longPressDuration) {
                    _shortPressDetected = true;
                } else {
                    _longPressDetected = true;
                }
            }
        }
    }

}

// Devuelve true si se detectó una pulsación corta y consume el evento.
bool Button::shortPress() {
    if (_shortPressDetected) {
        _shortPressDetected = false; // Consumir el evento
        return true;
    }
    return false;
}

// Devuelve true si se detectó una pulsación larga y consume el evento.
bool Button::longPress() {
    if (_longPressDetected) {
        _longPressDetected = false; // Consumir el evento
        return true;
    }
    return false;
}

// Devuelve true si el botón está actualmente presionado.
bool Button::isPressed() {
    return _pressed;
}

// Devuelve la duración de la pulsación actual.
unsigned long Button::heldDuration() {
    if (_pressed) {
        return millis() - _pressStartTime;
    }
    return 0;
}

// Devuelve la duración de la última pulsación completa.
unsigned long Button::lastPressDuration() {
    return _lastPressDuration;
}

// Devuelve el nombre del botón.
const char* Button::getName() const {
    return _name;
}

// Devuelve true UNA SOLA VEZ por pulsación cuando se alcanza la duración especificada.
bool Button::heldFor(unsigned long requiredDuration) {
    // Para que el evento se dispare, deben cumplirse 3 condiciones:
    // 1. El botón debe estar presionado (_pressed).
    // 2. El tiempo que lleva presionado (heldDuration) debe ser mayor o igual al requerido.
    // 3. La duración requerida debe ser mayor que la última duración que ya reportamos en esta pulsación.
    //    Esto asegura que el evento se dispare solo una vez por umbral y en orden ascendente.
    if (_pressed && (heldDuration() >= requiredDuration) && (requiredDuration > _lastHeldForReported)) {
        // Guardamos la duración de este evento para no volver a reportarlo,
        // ni reportar eventos de menor duración en esta misma pulsación.
        _lastHeldForReported = requiredDuration;
        return true;
    }

    return false;
}
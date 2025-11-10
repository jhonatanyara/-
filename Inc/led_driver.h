#ifndef LED_DRIVER_H
#define LED_DRIVER_H

#include <stdint.h>
#include "main.h"

// Tipos de datos públicos
typedef struct {
    GPIO_TypeDef *port;
    uint16_t pin;
} led_handle_t;

// API pública
void led_init(led_handle_t *led);// Inicializa el LED configurando el pin correspondiente como salida.
void led_on(led_handle_t *led);// Enciende el LED estableciendo el pin en alto.
void led_off(led_handle_t *led);// Apaga el LED estableciendo el pin en bajo.
void led_toggle(led_handle_t *led);// Cambia el estado del LED (si está encendido, lo apaga; si está apagado, lo enciende).

#endif // LED_DRIVER_H
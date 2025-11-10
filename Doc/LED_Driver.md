# Librería: LED Driver

## Objetivo
Esta documentación describe el diseño y uso de la librería `led_driver` para STM32 (proyecto basado en STM32L4). La librería proporciona una API simple y reentrante para controlar múltiples LEDs mediante `led_handle_t`.

## Principios aplicados
- Claridad y legibilidad: nombres descriptivos (`led_handle_t`, `led_init`, `led_on`, ...).
- Modularidad y encapsulamiento: la interfaz pública está en `Inc/led_driver.h`, la implementación en `Src/led_driver.c`.
- Robustez: comprobaciones nulas en las funciones públicas.
- Reusabilidad: los handles permiten múltiples instancias.
- Portabilidad: la librería usa tipos estándares y depende del HAL para abstracción de hardware.

## Archivos
- `Inc/led_driver.h` — Interfaz pública (tipos, prototipos).
- `Src/led_driver.c` — Implementación (usa HAL para operar los pines).

## Interfaz pública (`Inc/led_driver.h`)
- typedef struct {
-     GPIO_TypeDef *port;
-     uint16_t pin;
- } led_handle_t;

Funciones:
- void led_init(led_handle_t *led);
  - Inicializa el LED (asegura que esté apagado). Requiere que `led->port` y `led->pin` estén ya asignados.
- void led_on(led_handle_t *led);
- void led_off(led_handle_t *led);
- void led_toggle(led_handle_t *led);

Todas las funciones validan que `led` no sea NULL antes de operar.

## Ejemplo de uso (integración en `main.c`)
1. Declarar handles (por ejemplo en la sección `USER CODE BEGIN PV`):

```c
led_handle_t led1 = { .port = LD2_GPIO_Port, .pin = LD2_Pin };
led_handle_t led_ext = { .port = LED_EXT_GPIO_Port, .pin = LED_EXT_Pin };
```

2. Inicializar en `USER CODE BEGIN 2`:

```c
led_init(&led1);
led_init(&led_ext);
```

3. Usar en el bucle principal o callbacks:

```c
while (1) {
    led_toggle(&led1);
    HAL_Delay(500);
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
    if (GPIO_Pin == B1_Pin) {
        led_toggle(&led_ext);
    }
}
```

## Buenas prácticas y recomendaciones
- Mantén la configuración de pines generada por CubeMX; la librería asume que el GPIO ya está configurado como salida.
- No llames a funciones que bloqueen largo tiempo dentro de ISR.
- Documenta cada función en el `.h` con entradas/salidas y efectos secundarios.
- Si la librería crece, añade opciones de configuración vía macros (p. ej. activar logging con macros) en un bloque `#ifndef`.

## Notas sobre portabilidad
- `led_driver` utiliza HAL (STM32Cube HAL) para operaciones GPIO. Esto facilita la portabilidad entre familias STM32 si se vincula contra la HAL de la familia correspondiente.
- Evitar incluir headers específicos de otra familia en el `.h`; recomendar que los headers del proyecto (p. ej. `main.h`) expongan los tipos necesarios.

## Ejercicio propuesto
- Documentar la librería (esta página) y añadir comentarios en `Inc/led_driver.h` para cada función.
- Implementar control para `LED_DOOR` siguiendo la misma estructura (declarar handle, inicializar y usar en callback o bucle).

---
Archivo creado para apoyar la sesión de Programación Estructurada y la integración con CubeMX.

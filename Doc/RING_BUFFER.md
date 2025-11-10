# Siguiente Paso: Buffer Circular (Ring Buffer)

Este documento sirve como plantilla y recordatorio para implementar una librería de buffer circular que será útil en comunicaciones UART, logging y procesamiento de datos en el proyecto "Control de Sala".

## Requisitos funcionales
- Buffer FIFO de tamaño configurable en tiempo de compilación.
- API no bloqueante: push y pop devuelven estado (éxito/lleno/vacío).
- Reentrancia para un productor/consumidor en contexto simple (ISR/Thread) — documentar restricciones.
- Opción para consultar cantidad de elementos disponibles.

## Interfaz sugerida (led_style)

```c
#ifndef INC_RING_BUFFER_H_
#define INC_RING_BUFFER_H_

#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint8_t *buf;
    size_t head;
    size_t tail;
    size_t capacity; // tamaño del buffer
} ringbuf_t;

void ringbuf_init(ringbuf_t *rb, uint8_t *buffer_storage, size_t capacity);
int ringbuf_push(ringbuf_t *rb, uint8_t value); // 0 ok, -1 full
int ringbuf_pop(ringbuf_t *rb, uint8_t *out); // 0 ok, -1 empty
size_t ringbuf_size(const ringbuf_t *rb);

#endif
```

## Consideraciones de diseño
- Evitar operaciones costosas en ISRs; preferir marcar datos disponibles y procesar en contexto de tarea.
- Si se requiere acceso concurrente desde ISR y main, documentar el método de sincronización (deshabilitar interrupciones brevemente, usar atomic ops si disponibles).

## Próximos pasos
- Implementar `ringbuf.c` con pruebas unitarias (host) y ejemplo de uso con `huart2`.
- Añadir documentación de pruebas (`Doc/RING_BUFFER_TESTS.md`).


#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint8_t *buffer;
    uint16_t head;
    uint16_t tail;
    uint16_t capacity;
    bool itsfull; // Current size of the buffer
} ring_buffer_t;

void ring_buffer_init(ring_buffer_t *rb, uint8_t *buffer, uint16_t capacity);// Inicializa el ring buffer con el buffer proporcionado y su capacidad.
bool ring_buffer_write(ring_buffer_t *rb, uint8_t data);// Escribe un byte de datos en el ring buffer. Devuelve true si la escritura fue exitosa, false si el buffer está lleno.
bool ring_buffer_read(ring_buffer_t *rb, uint8_t *data);// Lee un byte de datos del ring buffer. Devuelve true si la lectura fue exitosa, false si el buffer está vacío.
uint16_t ring_buffer_count(ring_buffer_t *rb);// Devuelve el número de bytes actualmente almacenados en el ring buffer.
bool ring_buffer_is_empty(ring_buffer_t *rb);// Comprueba si el ring buffer está vacío.
bool ring_buffer_is_full(ring_buffer_t *rb);// Comprueba si el ring buffer está lleno.
void ring_buffer_flush(ring_buffer_t *rb);// Vacía el ring buffer, reiniciando los índices de cabeza y cola.

#endif // RING_BUFFER_H

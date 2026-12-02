#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "critical_sec.h"
#define BUFFER_SIZE 129
typedef struct{
    uint8_t head;
    uint8_t tail;
    uint8_t buffer[BUFFER_SIZE];
}ring_buffer_t;

bool push_byte(ring_buffer_t * buffer, const uint8_t b);
bool pop_byte(ring_buffer_t * buffer, uint8_t *b);
void rb_init(ring_buffer_t * buffer);
uint8_t snapshot(ring_buffer_t * buffer);

#include "ring_buffer.h"
uint32_t dropped = 0;

static bool is_full(ring_buffer_t * buffer)
{
    return ((buffer->head + 1) % (BUFFER_SIZE)) == buffer->tail;
}

static bool is_empty(ring_buffer_t * buffer)
{
    return buffer->head == buffer->tail;
}

bool push_byte(ring_buffer_t * buffer, const uint8_t b){
    irq_state_t state = enter_critical();
    if (is_full(buffer))
    {
        dropped++;
        exit_critical(state);
        return false;
    }
    buffer->buffer[buffer->head] = b;
    buffer->head = (buffer->head + 1) % BUFFER_SIZE;
    exit_critical(state);
    return true;
}

bool pop_byte(ring_buffer_t * buffer, uint8_t *b){
    irq_state_t state = enter_critical();
    if (is_empty(buffer))
    {
        exit_critical(state);
        return false;
    }
    *b = buffer->buffer[buffer->tail];

    buffer->tail = (buffer->tail + 1) % BUFFER_SIZE;

    exit_critical(state);
    return true;
}

void rb_init(ring_buffer_t * buffer){
    buffer->head = 0;
    buffer->tail = 0;
}

uint8_t snapshot(ring_buffer_t * buffer)
{
    irq_state_t state = enter_critical();
    uint8_t result = (buffer->head + BUFFER_SIZE - buffer->tail) % BUFFER_SIZE;
    exit_critical(state);
    return result;
}

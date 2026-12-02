#pragma once
#include <stdint.h>
#include "cmsis_compiler.h"
typedef uint32_t irq_state_t;

irq_state_t enter_critical(void);

void exit_critical(irq_state_t state);

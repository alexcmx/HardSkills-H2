#include "critical_sec.h"

irq_state_t enter_critical(void) {
    irq_state_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}

void exit_critical(irq_state_t state) {
    __set_PRIMASK(state);
}

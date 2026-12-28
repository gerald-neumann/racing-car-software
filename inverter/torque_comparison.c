#include "inverter/torque_comparison.h"

#include <stdlib.h>

#include "common/cycle.h"

/* More than 40 Nm difference for 60 ms is a fault of class 1. */
#define MAX_DIFFERENCE_NM 40
#define FAULT_AFTER_MS 60U

void torque_comparison_init(torque_comparison_t *comparison)
{
    comparison->difference_ms = 0U;
    comparison->fault = FAULT_NONE;
}

void torque_comparison_step(torque_comparison_t *comparison, int16_t requested_nm, int16_t measured_nm)
{
    if (abs((int)measured_nm - (int)requested_nm) <= MAX_DIFFERENCE_NM) {
        comparison->difference_ms = 0U;
        return;
    }
    comparison->difference_ms += CYCLE_MS;
    if (comparison->difference_ms >= FAULT_AFTER_MS) {
        comparison->fault = FAULT_CLASS_1;
    }
}

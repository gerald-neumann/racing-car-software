#ifndef RC1_TORQUE_COMPARISON_H
#define RC1_TORQUE_COMPARISON_H

#include <stdint.h>

#include "common/fault.h"

typedef struct {
    uint32_t difference_ms;
    fault_class_t fault;
} torque_comparison_t;

void torque_comparison_init(torque_comparison_t *comparison);

/* Call once per cycle. measured_nm comes from the phase currents. */
void torque_comparison_step(torque_comparison_t *comparison, int16_t requested_nm, int16_t measured_nm);

#endif

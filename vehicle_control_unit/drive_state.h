#ifndef RC1_DRIVE_STATE_H
#define RC1_DRIVE_STATE_H

#include <stdbool.h>
#include <stdint.h>

#include "common/fault.h"

/* Drive states of the car (GBRBPD2). */
typedef enum {
    DRIVE_STATE_READY,
    DRIVE_STATE_DRIVE,
    DRIVE_STATE_SAFE
} drive_state_t;

typedef struct {
    drive_state_t state;
    uint32_t start_held_ms;
    bool contactors_closed;
} drive_state_machine_t;

typedef struct {
    uint16_t brake_pressure_decibar;
    bool start_button_pressed;
    fault_class_t fault;
} drive_state_input_t;

void drive_state_init(drive_state_machine_t *machine);

/* Call once per cycle. */
void drive_state_step(drive_state_machine_t *machine, const drive_state_input_t *input);

#endif

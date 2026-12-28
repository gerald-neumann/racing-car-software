#include "vehicle_control_unit/drive_state.h"

#include "common/cycle.h"

/* PE4IJY0: brake pressed and start button held for 0.5 s. */
#define BRAKE_PRESSED_ABOVE_DECIBAR 150U
#define START_HOLD_MS 500U

static bool brake_is_pressed(uint16_t pressure_decibar)
{
    return pressure_decibar > BRAKE_PRESSED_ABOVE_DECIBAR;
}

void drive_state_init(drive_state_machine_t *machine)
{
    machine->state = DRIVE_STATE_READY;
    machine->start_held_ms = 0U;
    machine->contactors_closed = true;
}

static void enter_safe_state(drive_state_machine_t *machine)
{
    machine->state = DRIVE_STATE_SAFE;
    machine->start_held_ms = 0U;
    machine->contactors_closed = false;
}

void drive_state_step(drive_state_machine_t *machine, const drive_state_input_t *input)
{
    if (input->fault == FAULT_CLASS_1) {
        enter_safe_state(machine);
        return;
    }
    if (machine->state != DRIVE_STATE_READY) {
        return;
    }
    if (!input->start_button_pressed || !brake_is_pressed(input->brake_pressure_decibar)) {
        machine->start_held_ms = 0U;
        return;
    }
    machine->start_held_ms += CYCLE_MS;
    if (machine->start_held_ms >= START_HOLD_MS) {
        machine->state = DRIVE_STATE_DRIVE;
    }
}

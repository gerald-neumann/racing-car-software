#include "common/cycle.h"
#include "tests/check.h"
#include "vehicle_control_unit/drive_state.h"

static drive_state_machine_t hold_start_for_one_second(uint16_t brake_pressure_decibar)
{
    drive_state_machine_t machine;
    const drive_state_input_t input = {brake_pressure_decibar, true, FAULT_NONE};
    drive_state_init(&machine);
    for (uint32_t ms = 0U; ms < 1000U; ms += CYCLE_MS) {
        drive_state_step(&machine, &input);
    }
    return machine;
}

/* XI3Y3CI */
static void DriveState_StaysReady_WhenBrakePressureIsBelow15Bar(void)
{
    CHECK(hold_start_for_one_second(140U).state == DRIVE_STATE_READY);
    CHECK(hold_start_for_one_second(151U).state == DRIVE_STATE_DRIVE);
}

/* HY58SH1 */
static void DriveState_OpensContactors_OnClassOneFault(void)
{
    drive_state_machine_t machine = hold_start_for_one_second(300U);
    const drive_state_input_t fault = {0U, false, FAULT_CLASS_1};

    CHECK(machine.state == DRIVE_STATE_DRIVE);
    CHECK(machine.contactors_closed);
    drive_state_step(&machine, &fault);
    CHECK(machine.state == DRIVE_STATE_SAFE);
    CHECK(!machine.contactors_closed);
}

int main(void)
{
    RUN(DriveState_StaysReady_WhenBrakePressureIsBelow15Bar);
    RUN(DriveState_OpensContactors_OnClassOneFault);
    return EXIT_SUCCESS;
}

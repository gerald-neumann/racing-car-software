#include "common/cycle.h"
#include "inverter/torque_comparison.h"
#include "tests/check.h"

static fault_class_t fault_after_60_ms(int16_t requested_nm, int16_t measured_nm)
{
    torque_comparison_t comparison;
    torque_comparison_init(&comparison);
    for (uint32_t ms = 0U; ms < 60U; ms += CYCLE_MS) {
        torque_comparison_step(&comparison, requested_nm, measured_nm);
    }
    return comparison.fault;
}

/* CXS63TJ */
static void TorqueComparison_SetsFault_WhenDifferenceIsAbove40Nm(void)
{
    CHECK(fault_after_60_ms(100, 140) == FAULT_NONE);
    CHECK(fault_after_60_ms(100, 141) == FAULT_CLASS_1);
}

int main(void)
{
    RUN(TorqueComparison_SetsFault_WhenDifferenceIsAbove40Nm);
    return EXIT_SUCCESS;
}

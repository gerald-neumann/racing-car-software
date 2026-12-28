#include "common/cycle.h"
#include "tests/check.h"
#include "vehicle_control_unit/regeneration.h"

/* RF3E07I */
static void Regeneration_LimitsChange_To100NmIn100Ms(void)
{
    int16_t torque_nm = 0;
    for (uint32_t ms = 0U; ms < 100U; ms += CYCLE_MS) {
        torque_nm = regeneration_step(torque_nm, 300);
    }
    CHECK(torque_nm == 100);
}

int main(void)
{
    RUN(Regeneration_LimitsChange_To100NmIn100Ms);
    return EXIT_SUCCESS;
}

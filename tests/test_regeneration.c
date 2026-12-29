#include "common/cycle.h"
#include "tests/check.h"
#include "vehicle_control_unit/regeneration.h"

/* XNSHVGO */
static void Regeneration_LimitsChange_To60NmIn100Ms(void)
{
    int16_t torque_nm = 0;
    for (uint32_t ms = 0U; ms < 100U; ms += CYCLE_MS) {
        torque_nm = regeneration_step(torque_nm, 300);
    }
    CHECK(torque_nm == 60);
}

/* 0GRQKLK */
static void Regeneration_FadesOut_Between30And15KmH(void)
{
    CHECK(regeneration_fade_out(150, 80) == 150);
    CHECK(regeneration_fade_out(150, 30) == 150);
    CHECK(regeneration_fade_out(150, 25) == 100);
    CHECK(regeneration_fade_out(150, 20) == 50);
    CHECK(regeneration_fade_out(150, 15) == 0);
    CHECK(regeneration_fade_out(150, 0) == 0);
}

int main(void)
{
    RUN(Regeneration_LimitsChange_To60NmIn100Ms);
    RUN(Regeneration_FadesOut_Between30And15KmH);
    return EXIT_SUCCESS;
}

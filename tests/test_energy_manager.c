#include "tests/check.h"
#include "vehicle_control_unit/energy_manager.h"

#define LAPS 30U

/* Use per lap changes between fast laps and laps behind another car. */
static float used_in_lap(uint16_t lap)
{
    return lap % 3U == 0U ? 2.6F : 3.0F;
}

/* 131YYIU */
static void EnergyManager_PredictsCharge_WithinTwoPercent(void)
{
    race_energy_t race = {100.0F, 100.0F, 0U, LAPS};
    float at_half = 0.0F;

    CHECK(!energy_manager_predict(&race, &at_half));
    while (race.laps_done < LAPS) {
        race.charge_percent -= used_in_lap(race.laps_done);
        race.laps_done++;
        if (race.laps_done == LAPS / 2U) {
            CHECK(energy_manager_predict(&race, &at_half));
        }
    }
    CHECK(at_half > race.charge_percent - 2.0F && at_half < race.charge_percent + 2.0F);
}

int main(void)
{
    RUN(EnergyManager_PredictsCharge_WithinTwoPercent);
    return EXIT_SUCCESS;
}

#include "vehicle_control_unit/energy_manager.h"

bool energy_manager_predict(const race_energy_t *race, float *charge_at_end_percent)
{
    if (race->laps_done == 0U || race->laps_done > race->laps_total
        || race->charge_percent > race->start_charge_percent) {
        return false;
    }

    const float used_per_lap = (race->start_charge_percent - race->charge_percent) / (float)race->laps_done;
    const float laps_left = (float)(race->laps_total - race->laps_done);
    const float predicted = race->charge_percent - used_per_lap * laps_left;

    *charge_at_end_percent = predicted > 0.0F ? predicted : 0.0F;
    return true;
}

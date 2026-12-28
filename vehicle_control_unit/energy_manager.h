#ifndef RC1_ENERGY_MANAGER_H
#define RC1_ENERGY_MANAGER_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    float start_charge_percent;
    float charge_percent;
    uint16_t laps_done;
    uint16_t laps_total;
} race_energy_t;

/*
 * Predicts the charge at the end of the race from the average use per lap (T979FV7).
 * Call once per lap. Returns false when the input allows no prediction, for example before the first lap ends.
 */
bool energy_manager_predict(const race_energy_t *race, float *charge_at_end_percent);

#endif

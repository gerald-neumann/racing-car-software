#include "vehicle_control_unit/pedal_sensor.h"

#include <stdlib.h>

#include "common/cycle.h"

/* A difference above 8 % for 20 ms is a fault. */
#define MAX_DIFFERENCE_PERCENT 8
#define FAULT_AFTER_MS 20U
#define FULL_TRAVEL_PERCENT 100U

void pedal_sensor_init(pedal_sensor_t *sensor)
{
    sensor->difference_ms = 0U;
    sensor->fault = false;
}

static bool values_agree(uint8_t travel_percent, uint8_t force_percent)
{
    if (travel_percent > FULL_TRAVEL_PERCENT || force_percent > FULL_TRAVEL_PERCENT) {
        return false;
    }
    return abs((int)travel_percent - (int)force_percent) <= MAX_DIFFERENCE_PERCENT;
}

void pedal_sensor_step(pedal_sensor_t *sensor, uint8_t travel_percent, uint8_t force_percent)
{
    if (values_agree(travel_percent, force_percent)) {
        sensor->difference_ms = 0U;
        return;
    }
    sensor->difference_ms += CYCLE_MS;
    if (sensor->difference_ms >= FAULT_AFTER_MS) {
        sensor->fault = true;
    }
}

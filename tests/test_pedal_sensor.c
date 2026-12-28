#include "common/cycle.h"
#include "tests/check.h"
#include "vehicle_control_unit/pedal_sensor.h"

static pedal_sensor_t after_20_ms(uint8_t travel_percent, uint8_t force_percent)
{
    pedal_sensor_t sensor;
    pedal_sensor_init(&sensor);
    for (uint32_t ms = 0U; ms < 20U; ms += CYCLE_MS) {
        pedal_sensor_step(&sensor, travel_percent, force_percent);
    }
    return sensor;
}

/* 9VY3LO2 */
static void PedalSensor_ReportsFault_WhenBothValuesDifferBy9Percent(void)
{
    CHECK(!after_20_ms(50U, 57U).fault);
    CHECK(after_20_ms(50U, 59U).fault);
}

int main(void)
{
    RUN(PedalSensor_ReportsFault_WhenBothValuesDifferBy9Percent);
    return EXIT_SUCCESS;
}

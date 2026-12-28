#ifndef RC1_PEDAL_SENSOR_H
#define RC1_PEDAL_SENSOR_H

#include <stdbool.h>
#include <stdint.h>

/* Compares the two sensors of the brake pedal (7BM6G02). */
typedef struct {
    uint32_t difference_ms;
    bool fault;
} pedal_sensor_t;

void pedal_sensor_init(pedal_sensor_t *sensor);

/* Call once per cycle with both values in percent of the full pedal travel. */
void pedal_sensor_step(pedal_sensor_t *sensor, uint8_t travel_percent, uint8_t force_percent);

#endif

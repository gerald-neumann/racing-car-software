#ifndef RC1_TORQUE_REQUEST_H
#define RC1_TORQUE_REQUEST_H

#include <stdbool.h>
#include <stdint.h>

/* Torque request of the vehicle control unit as the inverter uses it (N3WPMWI). */
typedef struct {
    int16_t torque_nm;
    uint32_t missing_ms;
    bool locked; /* no torque until the driver releases the pedal */
} torque_request_t;

typedef struct {
    bool valid; /* alive counter and checksum are correct */
    int16_t torque_nm;
} torque_frame_t;

void torque_request_init(torque_request_t *request);

/* Call once per cycle. frame is NULL when no frame arrived. Returns the torque to apply. */
int16_t torque_request_step(torque_request_t *request, const torque_frame_t *frame);

#endif

#ifndef RC1_PIT_LIMITER_H
#define RC1_PIT_LIMITER_H

/* Holds the speed in the pit lane (69RQVOU). */
typedef struct {
    float integral_nm;
} pit_limiter_t;

void pit_limiter_init(pit_limiter_t *limiter);

/* Call once per cycle. Never returns more torque than the driver asks for. */
float pit_limiter_step(pit_limiter_t *limiter, float driver_torque_nm, float speed_kmh);

#endif

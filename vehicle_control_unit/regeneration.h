#ifndef RC1_REGENERATION_H
#define RC1_REGENERATION_H

#include <stdint.h>

/* Next regeneration torque on the way from current_nm to wished_nm. Call once per cycle. */
int16_t regeneration_step(int16_t current_nm, int16_t wished_nm);

/* Part of wished_nm that is left at this speed, so that the car does not jerk when it rolls out. */
int16_t regeneration_fade_out(int16_t wished_nm, int16_t speed_kmh);

#endif

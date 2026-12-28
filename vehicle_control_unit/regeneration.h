#ifndef RC1_REGENERATION_H
#define RC1_REGENERATION_H

#include <stdint.h>

/* Next regeneration torque on the way from current_nm to wished_nm. Call once per cycle. */
int16_t regeneration_step(int16_t current_nm, int16_t wished_nm);

#endif

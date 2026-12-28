#ifndef RC1_RAIN_LIGHT_H
#define RC1_RAIN_LIGHT_H

#include <stdbool.h>
#include <stdint.h>

#define RAIN_LIGHT_STRINGS 3U

/* True when at least one LED string draws no current although the light is on (5EWH2JU). */
bool rain_light_has_failed(const uint16_t string_current_ma[RAIN_LIGHT_STRINGS]);

#endif

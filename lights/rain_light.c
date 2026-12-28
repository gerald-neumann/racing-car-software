#include "lights/rain_light.h"

#include <stddef.h>

/* An intact string draws about 350 mA. */
#define OPEN_STRING_BELOW_MA 50U

bool rain_light_has_failed(const uint16_t string_current_ma[RAIN_LIGHT_STRINGS])
{
    for (size_t i = 0U; i < RAIN_LIGHT_STRINGS; i++) {
        if (string_current_ma[i] < OPEN_STRING_BELOW_MA) {
            return true;
        }
    }
    return false;
}

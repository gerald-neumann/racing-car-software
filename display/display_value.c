#include "display/display_value.h"

#include <stdio.h>

void display_value_format(char *text, int16_t value, uint32_t age_ms)
{
    (void)age_ms;
    (void)snprintf(text, DISPLAY_TEXT_SIZE, "%d", value);
}

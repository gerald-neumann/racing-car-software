#include "display/display_value.h"

#include <stdio.h>
#include <string.h>

/* The display never shows a frozen value (2GQ63RT). */
#define OLDEST_VALUE_MS 200U
#define DASHES "---"

void display_value_format(char *text, int16_t value, uint32_t age_ms)
{
    if (age_ms > OLDEST_VALUE_MS) {
        (void)memcpy(text, DASHES, sizeof(DASHES));
        return;
    }
    (void)snprintf(text, DISPLAY_TEXT_SIZE, "%d", value);
}

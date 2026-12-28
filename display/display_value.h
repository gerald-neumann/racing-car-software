#ifndef RC1_DISPLAY_VALUE_H
#define RC1_DISPLAY_VALUE_H

#include <stddef.h>
#include <stdint.h>

#define DISPLAY_TEXT_SIZE 7U

/* Writes the value for the steering wheel (ZLN1KS1). text holds DISPLAY_TEXT_SIZE characters. */
void display_value_format(char *text, int16_t value, uint32_t age_ms);

#endif

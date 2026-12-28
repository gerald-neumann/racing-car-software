#ifndef RC1_CELL_MONITOR_H
#define RC1_CELL_MONITOR_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint16_t voltage_mv;
    int8_t temperature_celsius;
} cell_t;

/* False as soon as one cell is too high or too hot, or when there is no cell to check (GLDV8VN). */
bool cell_monitor_contactors_may_close(const cell_t *cells, size_t count);

#endif

#include "battery_controller/cell_monitor.h"

#define OPEN_FROM_MV 4250U
#define OPEN_ABOVE_CELSIUS 60

bool cell_monitor_contactors_may_close(const cell_t *cells, size_t count)
{
    if (cells == NULL || count == 0U) {
        return false;
    }
    for (size_t i = 0U; i < count; i++) {
        if (cells[i].voltage_mv >= OPEN_FROM_MV || cells[i].temperature_celsius > OPEN_ABOVE_CELSIUS) {
            return false;
        }
    }
    return true;
}

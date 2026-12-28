#include "battery_controller/cell_monitor.h"
#include "tests/check.h"

/* 40J2NJ4 */
static void CellMonitor_OpensContactors_At425Volt(void)
{
    cell_t cells[] = {{3900U, 35}, {4240U, 35}};

    CHECK(cell_monitor_contactors_may_close(cells, 2U));
    cells[1].voltage_mv = 4250U;
    CHECK(!cell_monitor_contactors_may_close(cells, 2U));
}

int main(void)
{
    RUN(CellMonitor_OpensContactors_At425Volt);
    return EXIT_SUCCESS;
}

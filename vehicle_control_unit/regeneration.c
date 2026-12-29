#include "vehicle_control_unit/regeneration.h"

#include "common/cycle.h"

/* YORIDPQ: at most 60 Nm within 100 ms on the road. */
#define MAX_CHANGE_NM 60
#define MAX_CHANGE_WITHIN_MS 100
#define MAX_CHANGE_PER_CYCLE_NM (MAX_CHANGE_NM * (int)CYCLE_MS / MAX_CHANGE_WITHIN_MS)

int16_t regeneration_step(int16_t current_nm, int16_t wished_nm)
{
    const int change_nm = (int)wished_nm - (int)current_nm;

    if (change_nm > MAX_CHANGE_PER_CYCLE_NM) {
        return (int16_t)(current_nm + MAX_CHANGE_PER_CYCLE_NM);
    }
    if (change_nm < -MAX_CHANGE_PER_CYCLE_NM) {
        return (int16_t)(current_nm - MAX_CHANGE_PER_CYCLE_NM);
    }
    return wished_nm;
}

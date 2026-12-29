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

/* KOPSU3N: full above 30 km/h, none below 15 km/h, linear in between. */
#define FADE_OUT_START_KMH 30
#define FADE_OUT_END_KMH 15

int16_t regeneration_fade_out(int16_t wished_nm, int16_t speed_kmh)
{
    if (speed_kmh >= FADE_OUT_START_KMH) {
        return wished_nm;
    }
    if (speed_kmh <= FADE_OUT_END_KMH) {
        return 0;
    }
    return (int16_t)((int)wished_nm * (speed_kmh - FADE_OUT_END_KMH) / (FADE_OUT_START_KMH - FADE_OUT_END_KMH));
}

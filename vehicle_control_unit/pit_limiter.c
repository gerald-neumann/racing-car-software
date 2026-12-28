#include "vehicle_control_unit/pit_limiter.h"

#include "common/cycle.h"

#define TARGET_KMH 49.0F
#define GAIN_NM_PER_KMH 25.0F
#define INTEGRAL_NM_PER_KMH_S 20.0F
#define MS_PER_S 1000.0F

void pit_limiter_init(pit_limiter_t *limiter)
{
    limiter->integral_nm = 0.0F;
}

static float limit(float value, float low, float high)
{
    if (value < low) {
        return low;
    }
    return value > high ? high : value;
}

float pit_limiter_step(pit_limiter_t *limiter, float driver_torque_nm, float speed_kmh)
{
    const float error_kmh = TARGET_KMH - speed_kmh;
    const float highest_nm = driver_torque_nm > 0.0F ? driver_torque_nm : 0.0F;
    const float change_nm = INTEGRAL_NM_PER_KMH_S * error_kmh * (float)CYCLE_MS / MS_PER_S;

    limiter->integral_nm = limit(limiter->integral_nm + change_nm, 0.0F, highest_nm);
    return limit(GAIN_NM_PER_KMH * error_kmh + limiter->integral_nm, 0.0F, highest_nm);
}

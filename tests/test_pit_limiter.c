#include "common/cycle.h"
#include "tests/check.h"
#include "vehicle_control_unit/pit_limiter.h"

/* Simple car on a slope of 4 %. */
#define MASS_KG 800.0F
#define SLOPE_FORCE_N (MASS_KG * 9.81F * 0.04F)
#define WHEEL_FORCE_N_PER_NM 24.0F
#define KMH_PER_M_S 3.6F
#define CYCLE_S ((float)CYCLE_MS / 1000.0F)

/* O2VOEXR */
static void PitLimiter_Holds49KmH_OnFourPercentSlope(void)
{
    pit_limiter_t limiter;
    float speed_kmh = 49.0F;
    pit_limiter_init(&limiter);

    for (int cycle = 0; cycle < 4000; cycle++) {
        const float torque_nm = pit_limiter_step(&limiter, 200.0F, speed_kmh);
        const float force_n = torque_nm * WHEEL_FORCE_N_PER_NM - SLOPE_FORCE_N;
        speed_kmh += force_n / MASS_KG * CYCLE_S * KMH_PER_M_S;
        CHECK(speed_kmh > 48.0F && speed_kmh < 50.0F);
    }
}

int main(void)
{
    RUN(PitLimiter_Holds49KmH_OnFourPercentSlope);
    return EXIT_SUCCESS;
}

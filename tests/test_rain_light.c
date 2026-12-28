#include "lights/rain_light.h"
#include "tests/check.h"

/* 14HZVLM */
static void RainLight_ReportsFailure_WhenOneStringIsOpen(void)
{
    const uint16_t intact[RAIN_LIGHT_STRINGS] = {350U, 348U, 352U};
    const uint16_t one_open[RAIN_LIGHT_STRINGS] = {350U, 0U, 352U};

    CHECK(!rain_light_has_failed(intact));
    CHECK(rain_light_has_failed(one_open));
}

int main(void)
{
    RUN(RainLight_ReportsFailure_WhenOneStringIsOpen);
    return EXIT_SUCCESS;
}

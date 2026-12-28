#include "common/cycle.h"
#include "inverter/torque_request.h"
#include "tests/check.h"

static const torque_frame_t FULL_THROTTLE = {true, 210};

static int16_t lose_frames(torque_request_t *request, uint32_t duration_ms)
{
    int16_t torque_nm = 0;
    for (uint32_t ms = 0U; ms < duration_ms; ms += CYCLE_MS) {
        torque_nm = torque_request_step(request, NULL);
    }
    return torque_nm;
}

/* INCNYJV */
static void TorqueRequest_ReturnsZero_WhenFrameIsMissingFor15Ms(void)
{
    torque_request_t request;
    torque_request_init(&request);

    CHECK(torque_request_step(&request, &FULL_THROTTLE) == 210);
    CHECK(lose_frames(&request, 10U) == 210);
    CHECK(lose_frames(&request, CYCLE_MS) == 0);
}

int main(void)
{
    RUN(TorqueRequest_ReturnsZero_WhenFrameIsMissingFor15Ms);
    return EXIT_SUCCESS;
}

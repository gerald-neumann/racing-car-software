#include "inverter/torque_request.h"

#include <stddef.h>

#include "common/cycle.h"

#define TORQUE_OFF_AFTER_MS 15U

void torque_request_init(torque_request_t *request)
{
    request->torque_nm = 0;
    request->missing_ms = 0U;
    request->locked = false;
}

static bool pedal_is_released(const torque_frame_t *frame)
{
    return frame->torque_nm <= 0;
}

int16_t torque_request_step(torque_request_t *request, const torque_frame_t *frame)
{
    if (frame != NULL && frame->valid) {
        request->missing_ms = 0U;
        request->torque_nm = frame->torque_nm;
        if (pedal_is_released(frame)) {
            request->locked = false;
        }
    } else {
        request->missing_ms += CYCLE_MS;
        if (request->missing_ms >= TORQUE_OFF_AFTER_MS) {
            request->locked = true;
        }
    }
    return request->locked ? 0 : request->torque_nm;
}

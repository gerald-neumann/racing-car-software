#include "inverter/torque_request.h"

#include <stddef.h>

#include "common/cycle.h"

#define TORQUE_OFF_AFTER_MS 30U

void torque_request_init(torque_request_t *request)
{
    request->torque_nm = 0;
    request->missing_ms = 0U;
}

int16_t torque_request_step(torque_request_t *request, const torque_frame_t *frame)
{
    if (frame != NULL && frame->valid) {
        request->missing_ms = 0U;
        request->torque_nm = frame->torque_nm;
        return request->torque_nm;
    }
    request->missing_ms += CYCLE_MS;
    return request->missing_ms >= TORQUE_OFF_AFTER_MS ? 0 : request->torque_nm;
}

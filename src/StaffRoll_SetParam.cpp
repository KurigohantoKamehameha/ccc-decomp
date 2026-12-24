#include "game/staff_roll.h"
#include "game/state_of.h"

extern "C" void StaffRoll_SetParam(StateOf<StaffRollParams> *state, const StaffRollParams *v)
{
    if (*v != state->params) {
        StaffRollParams *params = &state->params;
        signed char f0 = v->f0;
        signed char finished = v->finished;
        params->f0 = f0;
        params->finished = finished;
    }
}

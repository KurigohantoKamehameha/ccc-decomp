#include "game/dead_end.h"
#include "game/state_of.h"

extern "C" void DeadEnd_SetParam(StateOf<DeadEndParams> *state, const DeadEndParams *v)
{
    if (*v != state->params) {
        DeadEndParams *params = &state->params;
        signed char busy = v->busy;
        signed char finished = v->finished;
        params->busy = busy;
        params->finished = finished;
    }
}

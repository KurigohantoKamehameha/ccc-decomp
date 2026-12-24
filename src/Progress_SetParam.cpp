#include "game/progress.h"
#include "game/state_of.h"

extern "C" void Progress_SetParam(StateOf<ProgressParams> *state, const ProgressParams *v)
{
    if (*v != state->params) {
        ProgressParams *params = &state->params;
        signed char finished = v->finished;
        params->finished = finished;
    }
}

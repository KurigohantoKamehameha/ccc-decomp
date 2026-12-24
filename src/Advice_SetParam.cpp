#include "game/advice.h"
#include "game/state_of.h"

extern "C" void Advice_SetParam(StateOf<AdviceParams> *state, const AdviceParams *v)
{
    if (*v != state->params) {
        AdviceParams *params = &state->params;
        signed char finished = v->finished;
        params->finished = finished;
    }
}

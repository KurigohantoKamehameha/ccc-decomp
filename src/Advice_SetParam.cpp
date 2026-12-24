#include "game/advice.h"
#include "game/state_of.h"

extern "C" void Advice_SetParam(void *stateArg, const AdviceParams *adviceParams)
{
    StateOf<AdviceParams> *state = (StateOf<AdviceParams> *)stateArg;
    if (*adviceParams != state->params) {
        AdviceParams *params = &state->params;
        signed char finished = adviceParams->finished;
        params->finished = finished;
    }
}

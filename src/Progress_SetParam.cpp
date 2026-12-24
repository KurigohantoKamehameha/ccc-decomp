#include "game/progress.h"
#include "game/state_of.h"

extern "C" void Progress_SetParam(void *stateArg, const ProgressParams *progressParams)
{
    StateOf<ProgressParams> *state = (StateOf<ProgressParams> *)stateArg;
    if (*progressParams != state->params) {
        ProgressParams *params = &state->params;
        signed char finished = progressParams->finished;
        params->finished = finished;
    }
}

#include "game/dead_end.h"
#include "game/state_of.h"

extern "C" void DeadEnd_SetParam(void *state, const DeadEndParams *deadEndParams)
{
    if (*deadEndParams != ((StateOf<DeadEndParams> *)state)->params) {
        DeadEndParams *params = &((StateOf<DeadEndParams> *)state)->params;
        signed char busy = deadEndParams->busy;
        signed char finished = deadEndParams->finished;
        params->busy = busy;
        params->finished = finished;
    }
}

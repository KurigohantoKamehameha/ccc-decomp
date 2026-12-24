#include "game/dead_end.h"
#include "game/state_of.h"
#include "game/dead_end_funcs.h"

void DeadEnd_SetParam(void *state, const DeadEndParams *deadEndParams)
{
    if (*deadEndParams != ((StateOf<DeadEndParams> *)state)->params) {
        DeadEndParams *params = &((StateOf<DeadEndParams> *)state)->params;
        signed char busy = deadEndParams->busy;
        signed char finished = deadEndParams->finished;
        params->busy = busy;
        params->finished = finished;
    }
}

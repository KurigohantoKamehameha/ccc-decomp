#include "game/sg.h"
#include "game/state_of.h"
#include "game/sg_funcs.h"

void Sg_SetParam(void *state, const SgParams *sgParams)
{
    if (*sgParams != ((StateOf<SgParams> *)state)->params) {
        SgParams *params = &((StateOf<SgParams> *)state)->params;
        *params = *sgParams;
    }
}

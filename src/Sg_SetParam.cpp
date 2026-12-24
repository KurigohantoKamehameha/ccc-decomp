#include "game/sg.h"
#include "game/state_of.h"

extern "C" void Sg_SetParam(StateOf<SgParams> *state, const SgParams *v)
{
    if (*v != state->params) {
        SgParams *params = &state->params;
        *params = *v;
    }
}

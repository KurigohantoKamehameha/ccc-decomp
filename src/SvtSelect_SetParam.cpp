#include "game/svt_select.h"
#include "game/state_of.h"

extern "C" void SvtSelect_SetParam(StateOf<SvtSelectParams> *state, const SvtSelectParams *v)
{
    if (*v != state->params) {
        SvtSelectParams *params = &state->params;
        *params = *v;
    }
}

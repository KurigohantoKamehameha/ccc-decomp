#include "game/option_menu.h"
#include "game/state_of.h"

extern "C" void OptionMenu_SetParam(StateOf<OptionMenuParams> *state, const OptionMenuParams *v)
{
    if (*v != state->params) {
        OptionMenuParams *params = &state->params;
        signed char started = v->started;
        signed char finished = v->finished;
        params->started = started;
        params->finished = finished;
    }
}

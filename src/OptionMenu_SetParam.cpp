#include "game/option_menu.h"
#include "game/state_of.h"

extern "C" void OptionMenu_SetParam(void *state, const OptionMenuParams *optionMenuParams)
{
    if (*optionMenuParams != ((StateOf<OptionMenuParams> *)state)->params) {
        OptionMenuParams *params = &((StateOf<OptionMenuParams> *)state)->params;
        signed char started = optionMenuParams->started;
        signed char finished = optionMenuParams->finished;
        params->started = started;
        params->finished = finished;
    }
}

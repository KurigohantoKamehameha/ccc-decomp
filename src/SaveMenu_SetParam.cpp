#include "game/save_menu.h"
#include "game/state_of.h"

extern "C" void SaveMenu_SetParam(StateOf<SaveMenuParams> *state, const SaveMenuParams *v)
{
    if (*v != state->params) {
        SaveMenuParams *params = &state->params;
        *params = *v;
    }
}

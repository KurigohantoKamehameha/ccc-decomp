#include "game/save_menu.h"
#include "game/state_of.h"

extern "C" void SaveMenu_SetParam(void *state, const SaveMenuParams *saveMenuParams)
{
    if (*saveMenuParams != ((StateOf<SaveMenuParams> *)state)->params) {
        SaveMenuParams *params = &((StateOf<SaveMenuParams> *)state)->params;
        *params = *saveMenuParams;
    }
}

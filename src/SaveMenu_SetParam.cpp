#include "game/save_menu.h"
#include "game/state_of.h"
#include "game/save_menu_funcs.h"

void SaveMenu_SetParam(void *state, const SaveMenuParams *saveMenuParams)
{
    if (*saveMenuParams != ((StateOf<SaveMenuParams> *)state)->params) {
        SaveMenuParams *params = &((StateOf<SaveMenuParams> *)state)->params;
        *params = *saveMenuParams;
    }
}

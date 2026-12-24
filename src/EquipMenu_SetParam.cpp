#include "game/equip_menu.h"
#include "game/state_of.h"
#include "game/equip_menu_funcs.h"

void EquipMenu_SetParam(ScreenState *state, const EquipMenuParams *equipMenuParams)
{
    if (*equipMenuParams != ((StateOf<EquipMenuParams> *)state)->params) {
        EquipMenuParams *params = &((StateOf<EquipMenuParams> *)state)->params;
        *params = *equipMenuParams;
    }
}

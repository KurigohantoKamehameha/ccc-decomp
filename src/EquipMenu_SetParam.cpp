#include "game/equip_menu.h"
#include "game/state_of.h"
struct Phase;

extern "C" void EquipMenu_SetParam(Phase *state, const EquipMenuParams *equipMenuParams)
{
    if (*equipMenuParams != ((StateOf<EquipMenuParams> *)state)->params) {
        EquipMenuParams *params = &((StateOf<EquipMenuParams> *)state)->params;
        *params = *equipMenuParams;
    }
}

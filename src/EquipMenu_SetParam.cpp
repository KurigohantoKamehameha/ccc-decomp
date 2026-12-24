#include "game/equip_menu.h"
#include "game/state_of.h"

extern "C" void EquipMenu_SetParam(StateOf<EquipMenuParams> *state, const EquipMenuParams *v)
{
    if (*v != state->params) {
        EquipMenuParams *params = &state->params;
        *params = *v;
    }
}

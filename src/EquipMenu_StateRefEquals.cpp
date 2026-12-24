#include "game/screen_state.h"
#include "game/equip_menu_funcs.h"

bool EquipMenu_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

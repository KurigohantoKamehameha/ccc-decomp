#include "game/screen_state.h"
#include "game/equip_menu_funcs.h"

bool EquipMenu_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return EquipMenu_StateRefEquals(state, &copy);
}

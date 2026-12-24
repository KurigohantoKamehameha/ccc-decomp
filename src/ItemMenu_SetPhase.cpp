#include "game/screen_state.h"
#include "game/item_menu_funcs.h"

void ItemMenu_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

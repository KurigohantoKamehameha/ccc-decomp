#include "game/screen_state.h"
#include "game/item_menu_funcs.h"

void ItemMenu_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force)
{
    bool eq = screenStateRef->current == *((const ScreenStateFunc *)methodPtr);
    bool ch = !eq;
    if (force)
        ch = true;
    if (ch) {
        screenStateRef->previous = screenStateRef->current;
        screenStateRef->current = *((const ScreenStateFunc *)methodPtr);
        screenStateRef->phase = 0;
    }
}

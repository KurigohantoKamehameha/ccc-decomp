#include "game/screen_state.h"
#include "game/name_entry_funcs.h"

void NameEntry_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force)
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

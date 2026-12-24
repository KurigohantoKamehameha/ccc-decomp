#include "game/screen_state.h"

extern "C" void DungeonSelect_SetStateRef(ScreenStateRef *h, const ScreenStateFunc *f, bool force)
{
    bool eq = h->current == *f;
    bool ch = !eq;
    if (force)
        ch = true;
    if (ch) {
        h->previous = h->current;
        h->current = *f;
        h->phase = 0;
    }
}

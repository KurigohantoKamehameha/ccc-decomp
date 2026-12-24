#include "game/hunting_hud.h"

extern "C" HuntingHud *g_HuntingHud;

extern "C" void HuntingHud_Hide(void)
{
    if (g_HuntingHud == 0) {
        return;
    }
    g_HuntingHud->flags = (g_HuntingHud->flags & -3);
    return;
}

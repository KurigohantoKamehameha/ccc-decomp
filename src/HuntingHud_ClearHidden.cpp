#include "game/hunting_hud.h"
#include "game/hunting_hud_funcs.h"

extern "C" HuntingHud *g_HuntingHud;

void HuntingHud_ClearHidden(void)
{
    if (g_HuntingHud == 0) {
        return;
    }
    g_HuntingHud->flags = (g_HuntingHud->flags & -5);
    return;
}

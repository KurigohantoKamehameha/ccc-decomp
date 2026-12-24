extern "C" {
#include "game/layout.h"
#include "game/battle_hud_funcs.h"
#include "game/layout_funcs.h"

extern const int g_HitIconImages[18];

void BattleHud_SetHitIcons(Layout *layout, unsigned int mask)
{
    int shown = 0;
    Layout_ShowPart(layout, (int)(void *)(5), 0);
    Layout_ShowPart(layout, (int)(void *)(6), 0);
    for (int i = 0; i < 18; ++i) {
        if (mask & (1u << i)) {
            int icon = g_HitIconImages[i];
            if (icon != -1) {
                int part = shown + 5;
                int image = icon;
                Layout_SetPart(layout, part, image);
                Layout_ShowPart(layout, (int)(void *)(part), 1);
                if (++shown >= 2)
                    break;
            }
        }
    }
}
}

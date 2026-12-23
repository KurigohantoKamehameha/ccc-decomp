#include "game/funcs.h"
extern "C" {
#include "game/layout.h"

extern const int D_089B16C4[18];
void Layout_SetPart(Layout *, int, int);

void BattleHud_SetHitIcons(Layout *layout, unsigned int mask)
{
    int shown = 0;
    Layout_ShowPart(layout, (void *)(5), 0);
    Layout_ShowPart(layout, (void *)(6), 0);
    for (int i = 0; i < 18; ++i) {
        if (mask & (1u << i)) {
            int icon = D_089B16C4[i];
            if (icon != -1) {
                int part = shown + 5;
                int image = icon;
                Layout_SetPart(layout, part, image);
                Layout_ShowPart(layout, (void *)(part), 1);
                if (++shown >= 2) break;
            }
        }
    }
}
}

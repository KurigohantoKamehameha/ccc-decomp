#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

extern "C" {
int Layout_SetMobPart(Layout *layout, int part, int image)
{
    if (layout->mob) {
        Script *s = layout->mob->layout;
        if (s) {
            Mob_SetPartFrame(s, part, image >> 16);
            Mob_SetPartImage(s, part, 0, image);
            return 1;
        }
    }
    return 0;
}
}

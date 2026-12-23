#include "game/layout_funcs.h"

int Layout_SetMobPart(Layout *l, int part, int image)
{
    if (l->mob) {
        Script *s = l->mob->layout;
        if (s) {
            Mob_SetPartFrame(s, part, image >> 16);
            Mob_SetPartImage(s, part, 0, image);
            return 1;
        }
    }
    return 0;
}

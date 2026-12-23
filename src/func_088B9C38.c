#include "game/layout_funcs.h"

int func_088B9C38(Layout *l, int part, int image, int index)
{
    if (l->mob) {
        Script *s = l->mob->layout;
        if (s) {
            Mob_SetPartFrame(s, part, image >> 16);
            Mob_SetPartImage(s, part, index, image);
            return 1;
        }
    }
    return 0;
}

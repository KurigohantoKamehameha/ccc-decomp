#include "game/layout_funcs.h"

void Layout_TryPlayMotion(Layout *l, int motion, unsigned char restart, unsigned char loop)
{
    if (l->mob) {
        Layout_PlayMotion(l, motion, restart, loop);
        l->mob->flags |= 1;
    }
}

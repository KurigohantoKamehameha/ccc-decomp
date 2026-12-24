#include "game/layout_funcs.h"

extern "C" {
void Layout_TryPlayMotion(Layout *layout, int motion, unsigned char restart, unsigned char loop)
{
    if (layout->mob) {
        Layout_PlayMotion(layout, motion, restart, loop);
        layout->mob->flags |= 1;
    }
}
}

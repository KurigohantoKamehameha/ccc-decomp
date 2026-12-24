#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

extern "C" {
void Layout_PlayMotion(Layout *layout, int motion, unsigned char restart, unsigned char loop)
{
    Mob *mob = layout->mob;
    if (mob) {
        mob->flags &= ~1u;
        if (restart || layout->motion != motion) {
            layout->motion = motion;
            if (motion >= 0) {
                int count = Layout_GetMobFlags(layout);
                Mob *current = layout->mob;
                layout->motionFrames = count;
                Mob_Play(current, -1, ((volatile Layout *)layout)->motion, loop != 0);
            }
        }
    }
}
}

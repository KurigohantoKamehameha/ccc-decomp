#include "game/layout_funcs.h"

void Layout_PlayMotion(Layout *l, int motion, unsigned char restart, unsigned char loop)
{
    Mob *mob = l->mob;
    if (mob) {
        mob->flags &= ~1u;
        if (restart || l->motion != motion) {
            l->motion = motion;
            if (motion >= 0) {
                int count = Layout_GetMobFlags(l);
                Mob *current = l->mob;
                l->motionFrames = count;
                Mob_Play(current, -1, ((volatile Layout *)l)->motion, loop != 0);
            }
        }
    }
}

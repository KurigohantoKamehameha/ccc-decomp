#include "game/layout.h"

struct Mob { unsigned int flags; };
int func_088B6D18(Layout *);
int Mob_Play(Mob *, int, int, int);
void Layout_PlayMotion(Layout *layout, int motion, unsigned char restart, unsigned char loop)
{
    Mob *mob = layout->mob;
    if (mob) {
        mob->flags &= ~1u;
        if (restart || layout->motion != motion) {
            layout->motion = motion;
            if (motion >= 0) {
                int count = func_088B6D18(layout);
                Mob *current = layout->mob;
                layout->motionFrames = count;
                Mob_Play(current, -1, ((volatile Layout *)layout)->motion, loop != 0);
            }
        }
    }
}

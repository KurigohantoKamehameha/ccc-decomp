#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
int Mob_Play(Mob *m, int anim, int frame, int loop)
{
    int r;
    if (loop) {
        m->flags |= 0x20;
        loop = 0;
        r = (int)Mob_StartAnim(m, anim, frame, loop);
        if (m == 0)
            goto fail;
        Mob_SetTime(m, -1);
        return r;
    }
    m->flags &= ~0x20;
    return (int)Mob_StartAnim(m, anim, frame, 0);
fail:
    return 0;
}
}

#include "game/script.h"
#include "game/actor_funcs.h"
#include "game/libc_funcs.h"
#include "game/script_funcs.h"
#include "game/script_op_funcs.h"

extern "C" {
void ScriptOp_PlayMotionOf(Script *s, int on, int keep, int two)
{
    int *a;
    int *b;
    Actor *act;
    Actor *tgt;
    char *p;
    int n;
    s->str = (char *)Script_ReadOpOperands2(s, s->pc, &a, &b);
    act = Actor_FindByName(s->str);
    tgt = act;
    p = s->str;
    n = strlen(p) + 1;
    s->pc = (int *)p + ((n + 3) & ~3) / 4;
    if (two) {
        tgt = Actor_FindByName(s->str);
        if (!tgt)
            tgt = act;
        p = s->str;
        n = strlen(p) + 1;
        s->pc = (int *)p + ((n + 3) & ~3) / 4;
    }
    if (act) {
        act->flags |= 8;
        if (on)
            *((unsigned int *)act->motionSet) |= 1;
        else
            *((unsigned int *)act->motionSet) &= ~1;
        if (!keep)
            *((unsigned int *)act->motionSet) &= ~4;
        Actor_PlayMotionOf(act, tgt, *a, *b, 0.0f);
        *((unsigned int *)act->motionSet) |= 4;
        act->scriptMotion = *b;
        act->footprintDelay = 4;
    }
}
}

#include "game/render_task.h"
#include "game/script.h"
#include "game/mob.h"
#include "game/libc_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/script_funcs.h"
#include "game/script_op_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
typedef struct Res {
    char p[0x84];
    int count;
} Res;

int *ScriptOp_MobCtrl(Script *s)
{
    int *pc;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int n;
        int v = Script_Arg(s, s->pc[1]);
        ResTable_Add((const char *)(s->pc + 2), v);
        pc = s->pc;
        n = strlen((const char *)(pc + 2)) + 1;
        pc += ((n + 3) & ~3) / 4 + 2;
        s->pc = pc;
        break;
    }
    case 1:
        ResTable_Remove(Script_Arg(s, s->pc[1]));
        s->pc += 2;
        break;
    case 2: {
        int i = Script_Arg(s, s->pc[1]);
        int v = Script_Arg(s, s->pc[2]);
        Res *r = (Res *)((RenderTask *)s->owner->tasks)[i].data;
        ((RenderTask *)s->owner->tasks)[i].param = Mob_CreateOrFail(v, (Script *)r, r->count, 0, 0);
        s->pc += 3;
        break;
    }
    case 3: {
        int i = Script_Arg(s, s->pc[1]);
        Mob *m = ((Mob *)((RenderTask *)s->owner->tasks)[i].param);
        if (m) {
            Mob_Delete(m);
            ((RenderTask *)s->owner->tasks)[i].param = 0;
        }
        s->pc += 2;
        break;
    }
    case 4: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int v = Script_Arg(s, s->pc[3]);
        ((Mob *)((RenderTask *)s->owner->tasks)[i].param)->packs[j] = v;
        s->pc += 4;
        break;
    }
    case 5: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int on = Script_Arg(s, s->pc[3]);
        Mob *m = ((Mob *)((RenderTask *)s->owner->tasks)[i].param);
        Mob_Play(m, -1, a, 0);
        if (on)
            m->flags |= 1;
        else
            m->flags &= ~1;
        s->pc += 4;
        break;
    }
    case 6: {
        int i = Script_Arg(s, s->pc[1]);
        RenderTask *r = &((RenderTask *)s->owner->tasks)[i];
        Mob *m = (Mob *)r->param;
        if (r->frame == -1) {
            s->pc += 2;
            return 0;
        }
        if (!(m->flags & 1) && !(m->flags & 2))
            return 0;
        s->pc += 2;
        break;
    }
    case 7: {
        int i = Script_Arg(s, s->pc[1]);
        unsigned int v = Script_Arg(s, s->pc[2]);
        ((Mob *)((RenderTask *)s->owner->tasks)[i].param)->flags |= v;
        s->pc += 3;
        break;
    }
    case 8: {
        int i = Script_Arg(s, s->pc[1]);
        unsigned int v = Script_Arg(s, s->pc[2]);
        ((Mob *)((RenderTask *)s->owner->tasks)[i].param)->flags &= ~v;
        s->pc += 3;
        break;
    }
    case 9: {
        int i = Script_Arg(s, s->pc[1]);
        int v = Script_Arg(s, s->pc[2]);
        Mob_SetTime(((Mob *)((RenderTask *)s->owner->tasks)[i].param), v);
        s->pc += 3;
        break;
    }
    case 10: {
        int i = Script_Arg(s, s->pc[1]);
        int v = Script_Arg(s, s->pc[2]);
        ((Mob *)((RenderTask *)s->owner->tasks)[i].param)->step = v;
        s->pc += 3;
        break;
    }
    case 11: {
        int i = Script_Arg(s, s->pc[1]);
        Mob *m = ((Mob *)((RenderTask *)s->owner->tasks)[i].param);
        s->res = 1;
        s->res2 = 1;
        if (!(m->flags & 1) && !(m->flags & 2)) {
            s->res = 0;
            s->res2 = 0;
        }
        s->pc += 2;
        break;
    }
    case 12: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int on = Script_Arg(s, s->pc[3]);
        Mob *m = ((Mob *)((RenderTask *)s->owner->tasks)[i].param);
        if (m->animIndex != a) {
            Mob_Play(m, -1, a, 0);
            if (on)
                m->flags |= 1;
            else
                m->flags &= ~1;
        }
        s->pc += 4;
        break;
    }
    }
    return s->pc;
}
}

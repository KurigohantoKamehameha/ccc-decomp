#include "game/funcs.h"
#include "game/protos.h"
#include "game/script.h"
typedef struct Mob { unsigned int flags; char p4[0x10]; int animIndex; char p18[4]; int *packs; char p20[4]; int step; } Mob;
typedef struct { char p0[4]; int frame; char p8[0x14]; void *data; char p20[4]; Mob *mob; char tail[480 - 0x28]; } Row;
typedef struct { char p[0x84]; int count; } Res;
unsigned int strlen(const char *s);
void Mob_SetTime(Mob *m, int v);
int *ScriptOp_MobCtrl(Script *s)
{
    int *pc;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int n;
        int v = Script_Arg(s, s->pc[1]);
        ResTable_Add(s->pc + 2, v);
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
        Res *r = (Res *)((Row *)s->owner->tasks)[i].data;
        ((Row *)s->owner->tasks)[i].mob = Mob_CreateOrFail(v, r, r->count, 0, 0);
        s->pc += 3;
        break;
    }
    case 3: {
        int i = Script_Arg(s, s->pc[1]);
        Mob *m = ((Row *)s->owner->tasks)[i].mob;
        if (m) {
            Mob_Delete(m);
            ((Row *)s->owner->tasks)[i].mob = 0;
        }
        s->pc += 2;
        break;
    }
    case 4: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int v = Script_Arg(s, s->pc[3]);
        ((Row *)s->owner->tasks)[i].mob->packs[j] = v;
        s->pc += 4;
        break;
    }
    case 5: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int on = Script_Arg(s, s->pc[3]);
        Mob *m = ((Row *)s->owner->tasks)[i].mob;
        Mob_Play(m, -1, a, 0);
        if (on) m->flags |= 1;
        else m->flags &= ~1;
        s->pc += 4;
        break;
    }
    case 6: {
        int i = Script_Arg(s, s->pc[1]);
        Row *r = &((Row *)s->owner->tasks)[i];
        Mob *m = r->mob;
        if (r->frame == -1) {
            s->pc += 2;
            return 0;
        }
        if (!(m->flags & 1) && !(m->flags & 2)) return 0;
        s->pc += 2;
        break;
    }
    case 7: {
        int i = Script_Arg(s, s->pc[1]);
        unsigned int v = Script_Arg(s, s->pc[2]);
        ((Row *)s->owner->tasks)[i].mob->flags |= v;
        s->pc += 3;
        break;
    }
    case 8: {
        int i = Script_Arg(s, s->pc[1]);
        unsigned int v = Script_Arg(s, s->pc[2]);
        ((Row *)s->owner->tasks)[i].mob->flags &= ~v;
        s->pc += 3;
        break;
    }
    case 9: {
        int i = Script_Arg(s, s->pc[1]);
        int v = Script_Arg(s, s->pc[2]);
        Mob_SetTime(((Row *)s->owner->tasks)[i].mob, v);
        s->pc += 3;
        break;
    }
    case 10: {
        int i = Script_Arg(s, s->pc[1]);
        int v = Script_Arg(s, s->pc[2]);
        ((Row *)s->owner->tasks)[i].mob->step = v;
        s->pc += 3;
        break;
    }
    case 11: {
        int i = Script_Arg(s, s->pc[1]);
        Mob *m = ((Row *)s->owner->tasks)[i].mob;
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
        Mob *m = ((Row *)s->owner->tasks)[i].mob;
        if (m->animIndex != a) {
            Mob_Play(m, -1, a, 0);
            if (on) m->flags |= 1;
            else m->flags &= ~1;
        }
        s->pc += 4;
        break;
    }
    }
    return s->pc;
}

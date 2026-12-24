#include "game/funcs.h"
#include "game/script.h"
typedef struct { unsigned int flags; char pad[0x184 - 4]; int color; int colorFrom; int colorTo; unsigned int colorFlags; int colorTime; int colorDuration; char tail[480 - 0x19C]; } Row;
int *ScriptOp_RenderAnim(Script *s)
{
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int i = Script_Arg(s, s->pc[1]);
        int v = Script_Arg(s, s->pc[2]);
        ((Row *)s->owner->tasks)[i].color = v;
        ((Row *)s->owner->tasks)[i].flags |= 1;
        pc = s->pc + 3;
        s->pc = pc;
        break;
    }
    case 1: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        ((Row *)s->owner->tasks)[i].colorFrom = ((Row *)s->owner->tasks)[i].color;
        ((Row *)s->owner->tasks)[i].colorTo = a;
        ((Row *)s->owner->tasks)[i].colorDuration = b;
        ((Row *)s->owner->tasks)[i].colorTime = 0;
        ((Row *)s->owner->tasks)[i].colorFlags &= ~0xF;
        ((Row *)s->owner->tasks)[i].colorFlags |= 1;
        ((Row *)s->owner->tasks)[i].flags |= 1;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    case 2: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        ((Row *)s->owner->tasks)[i].colorFrom = ((Row *)s->owner->tasks)[i].color;
        ((Row *)s->owner->tasks)[i].colorTo = a;
        ((Row *)s->owner->tasks)[i].colorDuration = b;
        ((Row *)s->owner->tasks)[i].colorTime = 0;
        ((Row *)s->owner->tasks)[i].colorFlags &= ~0xF;
        ((Row *)s->owner->tasks)[i].colorFlags |= 2;
        ((Row *)s->owner->tasks)[i].flags |= 1;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    case 3: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        ((Row *)s->owner->tasks)[i].colorFrom = ((Row *)s->owner->tasks)[i].color;
        ((Row *)s->owner->tasks)[i].colorTo = a;
        ((Row *)s->owner->tasks)[i].colorDuration = b;
        ((Row *)s->owner->tasks)[i].colorTime = 0;
        ((Row *)s->owner->tasks)[i].colorFlags &= ~0xF;
        ((Row *)s->owner->tasks)[i].colorFlags |= 8;
        ((Row *)s->owner->tasks)[i].flags |= 1;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    }
    return pc;
}

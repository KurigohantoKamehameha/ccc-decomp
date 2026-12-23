#include "game/funcs.h"
#include "game/script.h"
typedef struct { unsigned int f0; char pad[0x184 - 4]; int f184; int f188; int f18C; unsigned int f190; int f194; int f198; char tail[480 - 0x19C]; } Row;
int *ScriptOp_RenderAnim(Script *s)
{
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int i = Script_Arg(s, s->pc[1]);
        int v = Script_Arg(s, s->pc[2]);
        ((Row *)s->owner->tasks)[i].f184 = v;
        ((Row *)s->owner->tasks)[i].f0 |= 1;
        pc = s->pc + 3;
        s->pc = pc;
        break;
    }
    case 1: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        ((Row *)s->owner->tasks)[i].f188 = ((Row *)s->owner->tasks)[i].f184;
        ((Row *)s->owner->tasks)[i].f18C = a;
        ((Row *)s->owner->tasks)[i].f198 = b;
        ((Row *)s->owner->tasks)[i].f194 = 0;
        ((Row *)s->owner->tasks)[i].f190 &= ~0xF;
        ((Row *)s->owner->tasks)[i].f190 |= 1;
        ((Row *)s->owner->tasks)[i].f0 |= 1;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    case 2: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        ((Row *)s->owner->tasks)[i].f188 = ((Row *)s->owner->tasks)[i].f184;
        ((Row *)s->owner->tasks)[i].f18C = a;
        ((Row *)s->owner->tasks)[i].f198 = b;
        ((Row *)s->owner->tasks)[i].f194 = 0;
        ((Row *)s->owner->tasks)[i].f190 &= ~0xF;
        ((Row *)s->owner->tasks)[i].f190 |= 2;
        ((Row *)s->owner->tasks)[i].f0 |= 1;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    case 3: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        ((Row *)s->owner->tasks)[i].f188 = ((Row *)s->owner->tasks)[i].f184;
        ((Row *)s->owner->tasks)[i].f18C = a;
        ((Row *)s->owner->tasks)[i].f198 = b;
        ((Row *)s->owner->tasks)[i].f194 = 0;
        ((Row *)s->owner->tasks)[i].f190 &= ~0xF;
        ((Row *)s->owner->tasks)[i].f190 |= 8;
        ((Row *)s->owner->tasks)[i].f0 |= 1;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    }
    return pc;
}

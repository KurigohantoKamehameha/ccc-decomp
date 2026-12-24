#include "game/mob_part.h"
#include "game/script.h"
#include "game/script_funcs.h"
#include "game/script_op_funcs.h"

extern "C" {
int *ScriptOp_RenderAnim(Script *s)
{
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int i = Script_Arg(s, s->pc[1]);
        int v = Script_Arg(s, s->pc[2]);
        ((MobPart *)s->owner->tasks)[i].color.word = v;
        ((MobPart *)s->owner->tasks)[i].flags |= 1;
        pc = s->pc + 3;
        s->pc = pc;
        break;
    }
    case 1: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        ((MobPart *)s->owner->tasks)[i].colorFrom.word = ((MobPart *)s->owner->tasks)[i].color.word;
        ((MobPart *)s->owner->tasks)[i].colorTo.word = a;
        ((MobPart *)s->owner->tasks)[i].colorDuration = b;
        ((MobPart *)s->owner->tasks)[i].colorTime = 0;
        ((MobPart *)s->owner->tasks)[i].colorFlags &= ~0xF;
        ((MobPart *)s->owner->tasks)[i].colorFlags |= 1;
        ((MobPart *)s->owner->tasks)[i].flags |= 1;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    case 2: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        ((MobPart *)s->owner->tasks)[i].colorFrom.word = ((MobPart *)s->owner->tasks)[i].color.word;
        ((MobPart *)s->owner->tasks)[i].colorTo.word = a;
        ((MobPart *)s->owner->tasks)[i].colorDuration = b;
        ((MobPart *)s->owner->tasks)[i].colorTime = 0;
        ((MobPart *)s->owner->tasks)[i].colorFlags &= ~0xF;
        ((MobPart *)s->owner->tasks)[i].colorFlags |= 2;
        ((MobPart *)s->owner->tasks)[i].flags |= 1;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    case 3: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        ((MobPart *)s->owner->tasks)[i].colorFrom.word = ((MobPart *)s->owner->tasks)[i].color.word;
        ((MobPart *)s->owner->tasks)[i].colorTo.word = a;
        ((MobPart *)s->owner->tasks)[i].colorDuration = b;
        ((MobPart *)s->owner->tasks)[i].colorTime = 0;
        ((MobPart *)s->owner->tasks)[i].colorFlags &= ~0xF;
        ((MobPart *)s->owner->tasks)[i].colorFlags |= 8;
        ((MobPart *)s->owner->tasks)[i].flags |= 1;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    }
    return pc;
}
}

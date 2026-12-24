#include "game/render_task.h"
#include "game/funcs.h"
#include "game/script.h"

extern "C" {
void RenderTask_AnimateRot(Script *s, int angle, int b, int c, int d, int mode);

int *ScriptOp_23(Script *s)
{
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int v = Script_Arg(s, s->pc[3]);
        ((RenderTask *)s->owner->tasks)[i].rotation[j].current = (float)v;
        ((RenderTask *)s->owner->tasks)[i].rotation[j].flags &= ~0xF;
        ((RenderTask *)s->owner->tasks)[i].rotation[j].flags |= 0x80000000;
        ((RenderTask *)s->owner->tasks)[i].flags |= 3;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    case 1: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int v = Script_Arg(s, s->pc[3]);
        ((RenderTask *)s->owner->tasks)[i].rotation[j].from = (float)v;
        ((RenderTask *)s->owner->tasks)[i].rotation[j].flags &= ~0xF;
        ((RenderTask *)s->owner->tasks)[i].rotation[j].flags |= 0x80000001;
        ((RenderTask *)s->owner->tasks)[i].flags |= 1;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    case 2: {
        int angle = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        RenderTask_AnimateRot(s, angle, b, c, d, 1);
        pc = s->pc + 5;
        s->pc = pc;
        break;
    }
    case 3: {
        int angle = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        RenderTask_AnimateRot(s, angle, b, c, d, 2);
        pc = s->pc + 5;
        s->pc = pc;
        break;
    }
    case 4: {
        int angle = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        RenderTask_AnimateRot(s, angle, b, c, d, 3);
        pc = s->pc + 5;
        s->pc = pc;
        break;
    }
    }
    return pc;
}
}

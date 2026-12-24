#include "game/script.h"
#include "game/libc_funcs.h"
#include "game/script_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
Script *Script_Init(Script *s)
{
    float identity[16];
    float *mtx;
    s->flags = 0;
    s->speed = 0x100;
    s->pc = 0;
    s->depth = 0;
    s->subCount = 0;
    s->varCount = 0;
    s->base = 0;
    s->vars = 0;
    s->subs = 0;
    s->tasks = 0;
    mtx = s->mtx;
    s->taskCount = 0;
    s->exitCode = 0;
    s->f10 = 0;
    s->frameCode = 0;
    s->owner = 0;
    s->file = 0;
    Vfpu_Mat4Identity(identity);
    memcpy(mtx, identity, 0x40);
    s->layer = 0;
    memset(s->regs, 0, 0x28);
    return s;
}
}

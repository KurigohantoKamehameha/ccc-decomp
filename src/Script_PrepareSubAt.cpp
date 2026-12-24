#include "game/script_state.h"
extern "C" void *memset(void *, int, unsigned int);

extern "C" void Script_PrepareSubAt(Script *o, int i, int d)
{
    Script *p = &o->subs[i];
    p->pc = (int *)(((int)o->subs[i].base) + d);
    memset(((char *)&o->subs[i].regs), 0, 0x28);
    o->subs[i].depth = 0;
}

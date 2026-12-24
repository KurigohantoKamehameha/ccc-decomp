#include "game/script_state.h"
extern "C" void *memset(void *, int, unsigned int);

extern "C" void Script_PrepareSubAt(Script *script, int i, int d)
{
    Script *p = &script->subs[i];
    p->pc = (int *)(((int)script->subs[i].base) + d);
    memset(((char *)&script->subs[i].regs), 0, 0x28);
    script->subs[i].depth = 0;
}

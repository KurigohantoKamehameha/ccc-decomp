#include "game/script_state.h"
#include "game/libc_funcs.h"
#include "game/script_funcs.h"

void Script_PrepareSubAt(Script *script, int i, int d)
{
    Script *p = &script->subs[i];
    p->pc = (int *)(((int)script->subs[i].base) + d);
    memset(((char *)&script->subs[i].regs), 0, 0x28);
    script->subs[i].depth = 0;
}

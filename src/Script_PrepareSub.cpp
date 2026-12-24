#include "game/script.h"
#include "game/libc_funcs.h"
#include "game/script_funcs.h"

void Script_PrepareSub(Script *s, int offset)
{
    s->pc = (int *)(s->base + offset);
    memset(s->regs, 0, 0x28);
    s->depth = 0;
}

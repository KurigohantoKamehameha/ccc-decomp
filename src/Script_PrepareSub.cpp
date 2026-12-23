#include "game/script.h"

extern "C" int memset(void *, int, int);

extern "C" void Script_PrepareSub(Script *s, int offset)
{
    s->pc = (int *)(s->base + offset);
    memset(s->regs, 0, 0x28);
    s->depth = 0;
}

#include "game/script_state.h"

extern "C" int Script_GetCodeAddr(Script *p0, int p1)
{
    return (((int)p0->base) + p1);
}

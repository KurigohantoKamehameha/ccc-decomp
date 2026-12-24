#include "game/script_state.h"

extern "C" int Script_GetCodeAddr(Script *script, int p1)
{
    return (((int)script->base) + p1);
}

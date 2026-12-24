#include "game/script_state.h"
#include "game/script_funcs.h"

int Script_GetCodeAddr(Script *script, int p1)
{
    return (((int)script->base) + p1);
}

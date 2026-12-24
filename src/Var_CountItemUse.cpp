#include "game/var_funcs.h"
#include "game/story_vars.h"


void Var_CountItemUse(int add)
{
    Var_AddClamp(VAR_ITEMS_USED, add, 0, (int)((0x98967F)));
}

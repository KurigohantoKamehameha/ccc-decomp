#include "game/var_funcs.h"


void Var_CountItemUse(int add)
{
    Var_AddClamp(0x27, add, 0, (int)((0x98967F)));
}

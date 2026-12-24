#include "game/funcs.h"
extern "C" char D_98967F[];

extern "C" void Var_CountItemUse(int add)
{
    Var_AddClamp(0x27, add, 0, (int)((&D_98967F)));
}

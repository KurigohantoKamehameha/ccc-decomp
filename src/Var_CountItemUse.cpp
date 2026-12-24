#include "game/funcs.h"
extern "C" char D_98967F[];

extern "C" int Var_CountItemUse(int add)
{
    int result = Var_AddClamp(0x27, add, 0, (int)((&D_98967F)));
    return result;
}

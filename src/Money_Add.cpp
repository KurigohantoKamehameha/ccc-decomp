extern "C" {
#include "game/save.h"
#include "game/money_funcs.h"
#include "game/var_funcs.h"

void Money_Add(int add)
{
    int m = g_Save.money + add;
    g_Save.money = m;
    g_Save.money = m > 9999999 ? 9999999 : (m >= 0 ? m : 0);
    if (add > 0)
        Var_AddClamp(0x2F, add, 0, 999999999);
}
}

extern "C" {
#include "game/save.h"
#include "game/money_funcs.h"
#include "game/var_funcs.h"
#include "game/story_vars.h"

void Money_Add(int add)
{
    int money = g_Save.money + add;
    g_Save.money = money;
    g_Save.money = money > 9999999 ? 9999999 : (money >= 0 ? money : 0);
    if (add > 0)
        Var_AddClamp(VAR_MONEY_EARNED, add, 0, 999999999);
}
}

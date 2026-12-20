#include "game/funcs.h"
extern "C" {
#include "game/save.h"

void Money_Add(int n)
{
    int m = g_Save.money + n;
    g_Save.money = m;
    g_Save.money = m > 9999999 ? 9999999 : (m >= 0 ? m : 0);
    if (n > 0) Var_AddClamp(0x2F, n, 0, 999999999);
}

}

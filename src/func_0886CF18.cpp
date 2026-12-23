extern "C" {
#include "game/battle.h"
#include "game/battle_unit.h"
}



extern "C" void func_088570F4(struct BattleHud *, int, int, int, int, int, int);
extern "C" void func_08841760(void *, int);
extern "C" void func_08857678(struct BattleHud *, int, int, int, int, int, int, int);
extern "C" void func_08842C6C(BattleUnit *, int, int, int, int, int);

static inline void A1(struct BattleHud *const &c, const int &t, int f) { int a = -1; if (f > 0) a = f; func_08857678(c, t, a, -1, 12, 0, 0, 0); }
static inline void F(struct BattleHud *const &c, const int &t, int s) { int b; if (s > 0) b = s; else b = -1;func_08857678(c, t, -1, b, 12, 0, 0, 0); }
extern "C" void func_0886CF18(BattleUnit *update)
{
    if (!update->f1364)
        return;
    Battle*battle = 0;
    battle = Battle_Get();
    if (!battle)
        return;
    if (update->f1368 > 0)
    {
        func_088570F4(battle->hud, update->side, update->f1368, 12, 0, 0, 0);
        func_08841760(update->f4, 4);
    }
    int changed = 0;
    if (update->f136C > 0)
    {
        A1(battle->hud, update->side, update->f136C);
        changed = 1;
    }
    else
        if (update->f1370 >= 1)
        {
            F(battle->hud, update->side, update->f1370);
            changed = 1;
        }
    if (changed)
    {
        func_08842C6C(update, 0x119000A, 0, 105, 0, 0);
    }
}

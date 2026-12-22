extern "C" {
#include "game/battle.h"
}

struct BattleUpdate {
    char pad00[4];
    void *script;
    char pad08[12];
    int target;
    char pad18[0x1364 - 0x18];
    unsigned char enabled;
    int amount;
    int first;
    int second;
};

extern "C" void func_088570F4(int, int, int, int, int, int, int);
extern "C" void func_08841760(void *, int);
extern "C" void func_08857678(int, int, int, int, int, int, int, int);
extern "C" void func_08842C6C(BattleUpdate *, int, int, int, int, int);

static inline void A1(const int &c, const int &t, int f) { int a = -1; if (f > 0) a = f; func_08857678(c, t, a, -1, 12, 0, 0, 0); }
static inline void F(const int &c, const int &t, int s) { int b; if (s > 0) b = s; else b = -1;func_08857678(c, t, -1, b, 12, 0, 0, 0); }
extern "C" void func_0886CF18(BattleUpdate *update)
{
    if (!update->enabled)
        return;
    Battle*battle = 0;
    battle = Battle_Get();
    if (!battle)
        return;
    if (update->amount > 0)
    {
        func_088570F4(battle->f3E0, update->target, update->amount, 12, 0, 0, 0);
        func_08841760(update->script, 4);
    }
    int changed = 0;
    if (update->first > 0)
    {
        A1(battle->f3E0, update->target, update->first);
        changed = 1;
    }
    else
        if (update->second >= 1)
        {
            F(battle->f3E0, update->target, update->second);
            changed = 1;
        }
    if (changed)
    {
        func_08842C6C(update, 0x119000A, 0, 105, 0, 0);
    }
}

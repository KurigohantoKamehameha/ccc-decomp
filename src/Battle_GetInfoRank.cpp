#include "game/battle_unit.h"
#include "game/battle.h"
extern "C" {
int Save_GetDifficulty(void);
int Chara_GetInfoRank(int, int, int, int, int);
}

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

extern "C" int Battle_GetInfoRank(Battle *battle, int i, int maximum, int skipBonus)
{
    BattleUnit *u = battle->units[i];
    int id = u->infoRank;
    int n;
    if (id != -1) {
        n = id;
        if (!skipBonus && !Save_GetDifficulty() && id > 0 && id < 9)
            n = id + 1;
        n = Clamp(n, 0, 9);
    } else if (u) {
        int a = u->charaId, c = u->kind;
        int o = -1;
        if (i == 0) {
            BattleUnit *v = battle->units[2];
            if (v)
                o = v->kind;
        } else if (i == 1) {
            BattleUnit *v = battle->units[3];
            if (v)
                o = v->kind;
        }
        n = Chara_GetInfoRank(a, c, o, maximum, skipBonus);
    } else
        n = 6;
    return n;
}

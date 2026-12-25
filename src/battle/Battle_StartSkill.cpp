#include "game/battle.h"
#include "game/battle_funcs.h"

struct Params {
    unsigned char f0;
    int f4;
    unsigned char f8;
    int fC, f10, f14;
    float f18, f1C, f20, f24, f28, f2C, f30;
    int f34, f38;

    Params()
    {
        f0 = 0;
        f4 = -1;
        f8 = 0;
        f10 = 0;
        fC = 0;
        f14 = 0;
        f1C = 0.0f;
        f18 = 0.0f;
        f2C = 0.0f;
        f28 = 0.0f;
        f24 = 0.0f;
        f20 = 0.0f;
        f38 = 0;
        f34 = 0;
        f30 = -1.0f;
    }
};

extern "C" void BattleUnit_StartSkill(BattleUnit *, int, Params *);

void Battle_StartSkill(Battle *battle, int index, int id)
{
    Params params;
    BattleUnit_StartSkill(Battle_UnitAt(battle->units, index), id, &params);
}

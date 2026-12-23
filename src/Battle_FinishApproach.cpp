#include "game/vec.h"
#include "game/battle_unit.h"
#include "game/battle.h"
extern "C" Vec3W D_08A2D670[2];
extern "C" void BattleUnit_SetState(BattleUnit *,void *,void *);
extern "C" int BattleUnit_Show(BattleUnit *,unsigned char,int,int);
extern "C" void Battle_FinishApproach(Battle *b)
{
    BattleUnit **units = b->units;
    BattleUnit_SetState(units[0], 0, 0);
    BattleUnit_SetState(units[1], 0, 0);
    Vec3W *pos = D_08A2D670;
    (*(Vec3W *)&units[0]->position) = pos[0];
    (*(Vec3W *)&units[1]->position) = pos[1];
    BattleUnit_Show(units[0], 1, 0, 0);
    BattleUnit_Show(units[0], 1, 3, 0);
}

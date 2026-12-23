#include "game/vec.h"
#include "game/battle_unit.h"
#include "game/battle.h"
extern "C" Vec3W D_08A2D670[2];
extern "C" void func_08846008(BattleUnit *,void *,void *);
extern "C" int func_088673F8(BattleUnit *,unsigned char,int,int);
extern "C" void func_0884D2A4(Battle *b)
{
    BattleUnit **units = b->units;
    func_08846008(units[0], 0, 0);
    func_08846008(units[1], 0, 0);
    Vec3W *pos = D_08A2D670;
    (*(Vec3W *)&units[0]->position) = pos[0];
    (*(Vec3W *)&units[1]->position) = pos[1];
    func_088673F8(units[0], 1, 0, 0);
    func_088673F8(units[0], 1, 3, 0);
}

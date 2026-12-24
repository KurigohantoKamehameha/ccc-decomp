#include "game/funcs.h"
#include "game/protos.h"
#include "game/battle_param.h"

extern "C" {
void Field_StartBattle(int, int, int, int);
void BattleStart_SetFlags(int);
void BattleStart_SetParam(int);
void Field_GetBattleParam(BattleParam *);
void Battle_New(BattleParam *);

void Battle_StartFromField(int a0, int a1, int a2, int a3, int a4, int a5)
{
    BattleParam b;
    BattleParam a;
    Field_StartBattle(a0, a1, a2, a3);
    BattleStart_SetFlags(a4);
    BattleStart_SetParam(a5);
    GameState_Set(0);
    Field_GetBattleParam(&a);
    b = a;
    Battle_New(&b);
}
}

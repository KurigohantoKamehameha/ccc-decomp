#include "game/field_funcs.h"
#include "game/battle_param.h"
#include "game/battle_funcs.h"
#include "game/battle_start_funcs.h"
#include "game/game_state_funcs.h"

extern "C" {

void Battle_StartFromField(Actor *actor, Actor *actor2, int a2, int a3, int a4, int a5, float angle)
{
    Field_StartBattle((int)actor, (int)actor2, a2, a3, angle);
    BattleStart_SetFlags(a4);
    BattleStart_SetParam(a5);
    GameState_Set(0);
    BattleParam param = Field_GetBattleParam();
    Battle_New(&param);
}
}

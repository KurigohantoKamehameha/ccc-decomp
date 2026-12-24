#include "game/battle_unit.h"

extern "C" {

typedef int s32;
typedef signed char s8;
void BattleUnit_SetTurnTarget(BattleUnit *unit, s32 turnTarget, s32 arg2)
{
  int new_var;
  new_var = (arg2 & 0xFF) != 0;
  unit->turnTarget = turnTarget;
  unit->turnMode = (s32) new_var;
}

}

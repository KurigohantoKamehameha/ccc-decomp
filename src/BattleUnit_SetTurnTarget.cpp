#include "game/battle_unit.h"

extern "C" {

typedef int s32;
typedef signed char s8;
void BattleUnit_SetTurnTarget(BattleUnit *arg0, s32 arg1, s32 arg2)
{
  int new_var;
  new_var = (arg2 & 0xFF) != 0;
  arg0->fC8 = arg1;
  arg0->fCC = (s32) new_var;
}

}

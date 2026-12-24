#include "game/battle.h"

extern "C" {

typedef int s32;
typedef signed char s8;
extern s8 g_BattlePhase2Arg;
s32 Battle_BeginPhase2(Battle *arg0, s32 arg1)
{
  unsigned long new_var;
  int new_var2;
  new_var = 0;
  new_var2 = arg1 & 0xFF;
  arg0->phase = 2;
  g_BattlePhase2Arg = new_var2;
  return new_var;
}

}

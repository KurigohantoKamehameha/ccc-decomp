#ifndef GAME_UNIT_PATTERN_FUNCS_H
#define GAME_UNIT_PATTERN_FUNCS_H

struct BattleUnit;

extern "C" {
unsigned int UnitPattern_CheckConds(BattleUnit *unit, unsigned int cond1, int param_3, unsigned int cond2, int param_5, unsigned int type, unsigned int value1, unsigned int value2, unsigned int uStackX_0);
int UnitPattern_GetPriority(int k);
int UnitPattern_IsCommandAllowed(int arg0, int arg1);
}

#endif

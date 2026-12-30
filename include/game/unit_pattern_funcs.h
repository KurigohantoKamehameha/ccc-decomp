#ifndef GAME_UNIT_PATTERN_FUNCS_H
#define GAME_UNIT_PATTERN_FUNCS_H

typedef struct BattleUnit BattleUnit;

#ifdef __cplusplus
extern "C" {
#endif
int UnitPattern_CheckConds(BattleUnit *unit, int cond1, int join1, int cond2, int join2, int cond3, int value1, int value2, int value3);
int UnitPattern_GetPriority(int k);
int UnitPattern_IsCommandAllowed(int unused, int unused2);
#ifdef __cplusplus
}
#endif

#endif

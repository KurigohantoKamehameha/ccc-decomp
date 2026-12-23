#include "game/battle_unit.h"

extern int BattleUnit_CheckCond(BattleUnit *, int);
extern void BattleUnit_CreateEffectAt(BattleUnit *, int, int, void *, float, float, float);
extern int Effect_NeedsUnitMatrix(int, int);
extern void Model_GetWorldMatrixById(void *, void *, void *);
int BattleUnit_StartEffectAt(BattleUnit *s, int a, int b, int c, float x, float y, float z)
{
    int result = BattleUnit_CheckCond(s, c);
    if (result) {
        BattleUnit_CreateEffectAt(s, a, b, 0, x, y, z);
        if (Effect_NeedsUnitMatrix(a, s->kind))
            Model_GetWorldMatrixById(((char *)s->actor) + 0x3F0, 0, s->f1170);
    }
    return result;
}

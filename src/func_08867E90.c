#include "game/battle_unit.h"

extern int func_08866618(BattleUnit *, int);
extern void func_08843018(BattleUnit *, int, int, void *, float, float, float);
extern int func_088665CC(int, int);
extern void Model_GetWorldMatrixById(void *, void *, void *);
int func_08867E90(BattleUnit *s, int a, int b, int c, float x, float y, float z)
{
    int result = func_08866618(s, c);
    if (result) {
        func_08843018(s, a, b, 0, x, y, z);
        if (func_088665CC(a, s->kind))
            Model_GetWorldMatrixById(((char *)s->actor) + 0x3F0, 0, s->f1170);
    }
    return result;
}

#include "game/ref.h"
#include "game/rng.h"
#include "game/script_funcs.h"
#include "game/script_task.h"
#include "game/script_op_funcs.h"
#include "game/force_inline.h"

FORCE_INLINE void SetResult(Script *script, int value)
{
    script->res = value;
    script->res2 = value;
}

FORCE_INLINE void Store(Script *script, int *&target, int value)
{
    *target = value;
    SetResult(script, value);
}

FORCE_INLINE void Compare(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    SetResult(script, *a - *b);
}

FORCE_INLINE void Assign(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    int value = *b;
    script->res = value;
    *a = value;
    script->res2 = value;
}

FORCE_INLINE void Test(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    SetResult(script, *a & *b);
}

FORCE_INLINE void And(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    Store(script, a, *a & *b);
}

FORCE_INLINE void Or(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    Store(script, a, *a | *b);
}

FORCE_INLINE void Xor(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    Store(script, a, *a ^ *b);
}

FORCE_INLINE void Not(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    Store(script, a, ~*b);
}

FORCE_INLINE void Add(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    Store(script, a, *a + *b);
}

FORCE_INLINE void Subtract(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    Store(script, a, *a - *b);
}

FORCE_INLINE void Multiply(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    Store(script, a, *a * *b);
}

FORCE_INLINE void Divide(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    Store(script, a, *a / *b);
}

FORCE_INLINE void Modulo(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    Store(script, a, *a % *b);
}

FORCE_INLINE void AndNot(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    Store(script, a, *a & ~*b);
}

FORCE_INLINE void AddFloat(Script *script, float *&a, float *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, (int **)&a, (int **)&b);
    float sum = *a + *b;
    *a = sum;
    SetResult(script, (int)sum);
}

FORCE_INLINE void CompareFloat(Script *script, float *&a, float *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, (int **)&a, (int **)&b);
    SetResult(script, (int)(*a - *b));
}

FORCE_INLINE void AssignFloat(Script *script, float *&a, float *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, (int **)&a, (int **)&b);
    int value = (int)*b;
    *a = *b;
    SetResult(script, value);
}

FORCE_INLINE void RandomBelow(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    Rng rng;
    SetResult(script, rng.Next() % *a);
}

FORCE_INLINE void ShiftRight(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    *a >>= *b;
}

FORCE_INLINE void ShiftLeft(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    *a <<= *b;
}

FORCE_INLINE void RandomBetween(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    int low = *a;
    int range = *b - low;
    Rng rng;
    // Original bug: low and range are swapped, so the result is not between the two operands.
    SetResult(script, range + rng.Next() % low);
}

int *ScriptOp_Memory(Script *script)
{
    int *a;
    int *b;
    float *fa;
    float *fb;
    float *fc;
    float *fd;
    float *fe;
    float *ff;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        Compare(script, a, b);
        break;
    case 1:
        Assign(script, a, b);
        break;
    case 2:
        Test(script, a, b);
        break;
    case 3:
        And(script, a, b);
        break;
    case 4:
        Or(script, a, b);
        break;
    case 5:
        Xor(script, a, b);
        break;
    case 6:
        Not(script, a, b);
        break;
    case 7:
        Add(script, a, b);
        break;
    case 8:
        Subtract(script, a, b);
        break;
    case 9:
        Multiply(script, a, b);
        break;
    case 10:
        Divide(script, a, b);
        break;
    case 11:
        Modulo(script, a, b);
        break;
    case 12:
        AndNot(script, a, b);
        break;
    case 13:
        AddFloat(script, fa, fb);
        break;
    case 20:
        CompareFloat(script, fc, fd);
        break;
    case 21:
        AssignFloat(script, fe, ff);
        break;
    case 22:
        RandomBelow(script, a);
        break;
    case 23:
        ShiftRight(script, a, b);
        break;
    case 24:
        ShiftLeft(script, a, b);
        break;
    case 25:
        RandomBetween(script, a, b);
        break;
    }
    return script->pc;
}

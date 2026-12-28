#include "game/rng.h"
#include "game/rng.h"
#include "game/script_funcs.h"
#include "game/script_task.h"
#include "game/script_op_funcs.h"
#include "game/force_inline.h"

FORCE_INLINE int *Skip(Script *script, int words)
{
    script->pc += words;
    return script->pc;
}

FORCE_INLINE void PushReturn(Script *script, int *pc)
{
    script->stack[script->depth++] = pc;
}

FORCE_INLINE void JumpTo(Script *script, int offset)
{
    script->pc = (int *)(script->base + offset);
}

int *ScriptOp_Flow(Script *script)
{
    int *a;
    int *b;
    int *c;
    int *d;
    int *e;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        break;
    case 1:
        if (script->res != 0)
            return Skip(script, 2);
        break;
    case 2:
        if (script->res == 0)
            return Skip(script, 2);
        break;
    case 3:
        if (script->res <= 0)
            return Skip(script, 2);
        break;
    case 4:
        if (script->res < 0)
            return Skip(script, 2);
        break;
    case 5:
        if (script->res >= 0)
            return Skip(script, 2);
        break;
    case 6:
        if (script->res > 0)
            return Skip(script, 2);
        break;
    case 20:
        PushReturn(script, script->pc + 2);
        break;
    case 21:
        if (script->res != 0)
            return Skip(script, 2);
        PushReturn(script, script->pc + 2);
        break;
    case 22:
        if (script->res == 0)
            return Skip(script, 2);
        PushReturn(script, script->pc + 2);
        break;
    case 23:
        if (script->res <= 0)
            return Skip(script, 2);
        PushReturn(script, script->pc + 2);
        break;
    case 24:
        if (script->res < 0)
            return Skip(script, 2);
        PushReturn(script, script->pc + 2);
        break;
    case 25:
        if (script->res >= 0)
            return Skip(script, 2);
        PushReturn(script, script->pc + 2);
        break;
    case 26:
        if (script->res > 0)
            return Skip(script, 2);
        PushReturn(script, script->pc + 2);
        break;
    case 30:
        if (script->depth == 0)
            return 0;
        script->depth--;
        script->pc = script->stack[script->depth];
        return script->pc;
    case 31:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (*b >= *a || *b < 0)
            script->pc += *a;
        else
            JumpTo(script, script->pc[*b]);
        return script->pc;
    case 32:
        script->pc = Script_ReadOpOperands2(script, script->pc, &c, &d);
        if (*d >= *c || *d < 0) {
            script->pc += *c;
        } else {
            PushReturn(script, script->pc + *c);
            JumpTo(script, script->pc[*d]);
        }
        return script->pc;
    case 33: {
        int weightSum = 0;
        int i;
        int n;
        int roll;
        int *choice;
        int target;
        script->pc = Script_ReadOpOperand(script, script->pc, &e);
        for (i = 0; i < *e; i++)
            weightSum += script->pc[i * 2];
        Rng rng;
        int random = rng.Next() % weightSum;
        choice = script->pc;
        i = 0;
        for (roll = random - *choice; roll >= 0; roll -= *choice) {
            choice += 2;
            i++;
        }
        n = *e;
        if (i >= n) {
            int last = n - 1;
            choice = script->pc + last * 2;
        }
        target = choice[1];
        if (target != 0)
            JumpTo(script, target);
        else
            script->pc += n * 2;
        return script->pc;
    }
    case 34: {
        int operand = script->pc[2];
        if (script->res2 != operand)
            return Skip(script, 3);
        break;
    }
    case 35: {
        int operand = script->pc[2];
        if (script->res2 == operand)
            return Skip(script, 3);
        break;
    }
    case 36: {
        int operand = script->pc[2];
        if (script->res2 <= operand)
            return Skip(script, 3);
        break;
    }
    case 37: {
        int operand = script->pc[2];
        if (script->res2 < operand)
            return Skip(script, 3);
        break;
    }
    case 38: {
        int operand = script->pc[2];
        if (operand <= script->res2)
            return Skip(script, 3);
        break;
    }
    case 39: {
        int operand = script->pc[2];
        if (operand < script->res2)
            return Skip(script, 3);
        break;
    }
    }
    JumpTo(script, script->pc[1]);
    return script->pc;
}

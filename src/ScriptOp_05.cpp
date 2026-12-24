#include "game/script.h"
#include "game/script_funcs.h"
#include "game/script_op_funcs.h"

extern "C" {
int *ScriptOp_05(Script *s)
{
    int op = (s->pc[0] >> 8) & 0xFF;
    int *val = 0;
    int v;
    int idx;
    s->pc = Script_ReadOpOperand(s, s->pc, &val);
    v = *val;
    idx = s->pc[0];
    switch (op) {
    case 0:
        s->owner->vars[idx] = v;
        break;
    case 1:
        s->owner->vars[idx] += v;
        break;
    case 2:
        s->owner->vars[idx] -= v;
        break;
    case 3:
        s->owner->vars[idx] *= v;
        break;
    case 4:
        s->owner->vars[idx] /= v;
        break;
    case 5:
        s->owner->vars[idx] %= v;
        break;
    }
    s->pc += 2;
    return s->pc;
}
}

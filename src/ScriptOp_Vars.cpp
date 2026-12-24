#include "game/script.h"
#include "game/script_funcs.h"
#include "game/script_op_funcs.h"

extern "C" {
int *ScriptOp_Vars(Script *s)
{
    int v = Script_Arg(s, s->pc[1]);
    int idx = Script_VarIndex(s, s->pc[2]);
    switch ((s->pc[0] >> 8) & 0xFF) {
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
    s->pc += 3;
    return s->pc;
}
}

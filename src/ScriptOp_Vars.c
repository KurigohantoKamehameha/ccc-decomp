#include "game/funcs.h"
#include "game/script.h"
int func_0893ADC8(Script *s, int a);
int *ScriptOp_Vars(Script *s)
{
    int v = Script_Arg(s, s->pc[1]);
    int idx = func_0893ADC8(s, s->pc[2]);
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

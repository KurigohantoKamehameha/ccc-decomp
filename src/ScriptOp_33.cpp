#include "game/script.h"
#include "game/script_op_funcs.h"

extern "C" int func_08806D18(void);

int *ScriptOp_33(Script *s)
{
    if (((*s->pc >> 8) & 0xFF) == 5) {
        int v = func_08806D18();
        s->res = v;
        s->res2 = v;
        s->pc++;
    }
    return s->pc;
}

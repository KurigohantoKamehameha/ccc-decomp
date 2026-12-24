#include "game/script.h"
#include "game/field_status_funcs.h"
#include "game/script_op_funcs.h"

int *ScriptOp_31(Script *s)
{
    if (((*s->pc >> 8) & 0xFF) == 0) {
        int v = FieldStatus_GetFlags();
        s->res = v;
        s->res2 = v;
        s->pc++;
    }
    return s->pc;
}

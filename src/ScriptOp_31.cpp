#include "game/script.h"

extern "C" int FieldStatus_GetFlags(void);

extern "C" int *ScriptOp_31(Script *s)
{
    if (((*s->pc >> 8) & 0xFF) == 0) {
        int v = FieldStatus_GetFlags();
        s->res = v;
        s->res2 = v;
        s->pc++;
    }
    return s->pc;
}

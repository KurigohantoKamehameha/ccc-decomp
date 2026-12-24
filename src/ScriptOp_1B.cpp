#include "game/script_context.h"
#include "game/script.h"
#include "game/area_shape_funcs.h"
#include "game/script_funcs.h"
#include "game/script_op_funcs.h"
#include "game/script_context_globals.h"

extern "C" {

int *ScriptOp_1B(Script *s)
{
    int *a;
    int *b;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 10:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        AreaShape_DeleteById(*a);
        break;
    case 11: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = AreaShape_RemoveGroup((void *)*a, *b);
        s->res = v;
        s->res2 = v;
        break;
    }
    case 12:
        AreaShape_DeleteByFieldObj(((int)g_ScriptContext.object));
        s->pc++;
        break;
    case 13:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        AreaShape_SetActive(*a, *b);
        break;
    }
    return s->pc;
}
}

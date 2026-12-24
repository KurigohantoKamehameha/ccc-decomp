#include "game/save.h"
#include "game/script.h"
#include "game/script_funcs.h"
#include "game/script_op_funcs.h"

extern "C" {
int *ScriptOp_Money(Script *s)
{
    int *val = 0;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int r;
        s->pc = Script_ReadOpOperand(s, s->pc, &val);
        s->res = 0;
        s->res2 = 0;
        {
            int m = g_Save.money;
            r = *val < m;
        }
        s->res = r;
        s->res2 = r;
        break;
    }
    case 1:
        s->pc = Script_ReadOpOperand(s, s->pc, &val);
        g_Save.money += *val;
        break;
    case 2:
        s->pc = Script_ReadOpOperand(s, s->pc, &val);
        g_Save.money = *val;
        break;
    }
    return s->pc;
}
}

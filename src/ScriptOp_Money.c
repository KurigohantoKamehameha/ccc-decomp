#include "game/save.h"
typedef struct Script { char pad0[8]; int *pc; char padC[0x70 - 0xC]; int f70; int f74; } Script;
int *Script_ReadOpOperand(Script *s, int *pc, int **out);
int *ScriptOp_Money(Script *s)
{
    int *val = 0;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int r;
        s->pc = Script_ReadOpOperand(s, s->pc, &val);
        s->f70 = 0;
        s->f74 = 0;
        { int m = g_Save.money; r = *val < m; }
        s->f70 = r;
        s->f74 = r;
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

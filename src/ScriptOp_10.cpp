#include "game/script.h"
#include "game/pad_funcs.h"
#include "game/script_funcs.h"
#include "game/script_op_funcs.h"

extern "C" {
typedef struct Btn
{
    int f0;
    int state;
} Btn;

typedef struct Pad
{
    char p[8];
    Btn btn[1];
} Pad;

extern Pad g_Pad;

int *ScriptOp_10(Script *s)
{
    int *a;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int st, r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        st = g_Pad.btn[*a].state;
        r = 0;
        if (st == 0 || st == 1)
            r = 1;
        r = (unsigned char)r;
        s->res = r;
        s->res2 = r;
        break;
    }
    case 1: {
        int r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = (unsigned char)(g_Pad.btn[*a].state == 0);
        s->res = r;
        s->res2 = r;
        break;
    }
    case 2: {
        int st, r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        st = g_Pad.btn[*a].state;
        r = 0;
        if (st == 2 || st == 3)
            r = 1;
        r = (unsigned char)r;
        s->res = r;
        s->res2 = r;
        break;
    }
    case 3: {
        int r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = (unsigned char)(g_Pad.btn[*a].state == 2);
        s->res = r;
        s->res2 = r;
        break;
    }
    case 4: {
        int r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Pad_IsFastRepeat((PadRepeat *)&g_Pad, *a);
        s->res = r;
        s->res2 = r;
        break;
    }
    }
    return s->pc;
}
}

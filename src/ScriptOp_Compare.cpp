#include "game/script.h"
#include "game/script_funcs.h"
#include "game/script_op_funcs.h"

extern "C" {
int *ScriptOp_Compare(Script *s)
{
    int x = Script_Arg(s, s->pc[1]);
    int y = Script_Arg(s, s->pc[2]);
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0:
        if (x != y) {
            s->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 1:
        if (x == y) {
            s->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 2:
        if (x >= y) {
            s->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 3:
        if (x > y) {
            s->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 4:
        if (x <= y) {
            s->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 5:
        if (x < y) {
            s->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 6:
        if ((x & y) == 0) {
            s->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 7:
        if ((x & y) != 0) {
            s->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 8:
        if (y >= x || y < 0) {
            int k = (x + 3) * 4;
            s->pc = (int *)((char *)pc + k);
        } else {
            int off = (pc + 3)[y];
            s->pc = (int *)(s->base + off);
        }
        return s->pc;
    }
    {
        int off = pc[3];
        pc = (int *)(s->base + off);
    }
    s->pc = pc;
    return pc;
}
}

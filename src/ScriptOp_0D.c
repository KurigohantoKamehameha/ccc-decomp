#include "game/script.h"

typedef struct Sub { char pad0[0x48]; char state[1]; } Sub;
typedef struct Menu { char pad0[0x48]; Sub *sub; } Menu;
extern Menu *D_08A29B10;
void func_08914454(Sub *s, int on);
int func_08914714(Menu *m);
int func_089153CC(void *p, int a);
int *ScriptOp_0D(Script *s)
{
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        func_08914454(D_08A29B10->sub, 1);
        s->pc++;
        break;
    case 1:
        func_08914454(D_08A29B10->sub, 0);
        s->pc++;
        break;
    case 2: {
        int v = func_08914714(D_08A29B10);
        s->res = v;
        s->res2 = v;
        s->pc++;
        break;
    }
    case 3:
        s->res = 0;
        s->res2 = 0;
        if (func_089153CC(D_08A29B10->sub->state, 0) == 0) {
            s->res = 1;
            s->res2 = 1;
        }
        s->pc++;
        break;
    }
    return s->pc;
}

#include "game/script.h"

typedef struct Sub { char pad0[0x48]; char state[1]; } Sub;
typedef struct Menu { char pad0[0x48]; Sub *sub; } Menu;
extern Menu *D_08A29B10;
void SaveDialogTask_Request(Sub *s, int on);
int SystemDialog_IsBusy(Menu *m);
int SaveDialog_GetMode(void *p, int a);
int *ScriptOp_0D(Script *s)
{
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        SaveDialogTask_Request(D_08A29B10->sub, 1);
        s->pc++;
        break;
    case 1:
        SaveDialogTask_Request(D_08A29B10->sub, 0);
        s->pc++;
        break;
    case 2: {
        int v = SystemDialog_IsBusy(D_08A29B10);
        s->res = v;
        s->res2 = v;
        s->pc++;
        break;
    }
    case 3:
        s->res = 0;
        s->res2 = 0;
        if (SaveDialog_GetMode(D_08A29B10->sub->state, 0) == 0) {
            s->res = 1;
            s->res2 = 1;
        }
        s->pc++;
        break;
    }
    return s->pc;
}

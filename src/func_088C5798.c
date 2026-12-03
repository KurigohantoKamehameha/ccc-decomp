#include "game/save.h"
extern char D_08A2CDA0[1];
extern int D_08A29448;
int TriggerUse_ReleasePack(void *);
void List_Release(void *, int);
void Mem_Free(void *);
typedef struct O { char pad[0x44]; void *vt; } O;
void func_088C5798(O *o, int f)
{
    if (o) {
        o->vt = D_08A2CDA0;
        TriggerUse_ReleasePack(o);
        D_08A29448 = 0;
        g_GameState.flags &= ~0x100000;
        List_Release(o, 0);
        if (f & 1)
            Mem_Free(o);
    }
}

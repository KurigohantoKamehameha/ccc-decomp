#include "game/actor_funcs.h"

extern "C" {
extern Actor g_ActorMgr[4];
int DList_Count(ActorLink *);

int ActorMgr_Count(int idx)
{
    int i, end, sum;
    if (idx == -1) {
        i = 0;
        end = 4;
    } else {
        i = idx;
        end = idx + 1;
    }
    sum = 0;
    for (; i < end; i++)
        sum += DList_Count(&g_ActorMgr[i].node);
    return sum;
}
}

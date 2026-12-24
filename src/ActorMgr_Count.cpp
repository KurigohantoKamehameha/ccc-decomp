#include "game/actor_funcs.h"
#include "game/d_list_funcs.h"
#include "game/actor_flag_groups.h"

extern "C" {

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
        sum += DList_Count((DListNode *)&g_ActorMgr[i].node);
    return sum;
}
}

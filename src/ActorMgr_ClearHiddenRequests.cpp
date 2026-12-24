#include "game/funcs.h"
#include "game/protos.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_HiddenRequests;

void ActorMgr_ClearHiddenRequests(void)
{
    void **temp_s2;
    void **var_a0;
    void *temp_s1;

    var_a0 = (*(void ***)((char *)(&g_HiddenRequests) + 4));
    if (var_a0 != &g_HiddenRequests) {
        do {
            temp_s1 = *var_a0;
            temp_s2 = (*(void ***)((char *)temp_s1 + 0x10));
            DList_Remove(((void *)((signed char *)temp_s1 + 0xC)));
            Mem_Free(temp_s1);
            var_a0 = temp_s2;
        } while (var_a0 != &g_HiddenRequests);
    }
}

#ifdef __cplusplus
}
#endif

#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int ListLink_Dtor(int, int);

void ScriptTaskList_Dtor(int arg0, int arg1)
{
    if (arg0 != 0) {
        ListLink_Dtor(arg0, 0);
        if (arg1 & 1) {
            Mem_Free((void *)(arg0));
        }
    }
}

#ifdef __cplusplus
}
#endif

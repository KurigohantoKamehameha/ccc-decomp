#include "game/list_link_funcs.h"
#include "game/mem_funcs.h"
#include "game/script_task_list_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void ScriptTaskList_Dtor(int arg0, int arg1)
{
    if (arg0 != 0) {
        ListLink_Dtor((ObjFileEntry *)arg0, 0);
        if (arg1 & 1) {
            Mem_Free((void *)(arg0));
        }
    }
}

#ifdef __cplusplus
}
#endif

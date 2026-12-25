#include "game/list_link_funcs.h"
#include "game/mem_funcs.h"
#include "game/script_task_list_funcs.h"

void ScriptTaskList_Dtor(ScriptTaskLink *list, int flags)
{
    if (list) {
        ListLink_Dtor((ObjFileEntry *)list, 0);
        if (flags & 1)
            Mem_Free(list);
    }
}

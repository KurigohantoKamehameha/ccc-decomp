#include "game/script_task_funcs.h"

#define NULL 0

#ifdef __cplusplus
extern "C" {
#endif
extern int g_ScriptTaskList;

void *ScriptTask_FindById(int arg0)
{
    void *temp_v0;
    void *var_a1;

    var_a1 = (*(void **)((char *)(&g_ScriptTaskList) + 4));
    if (arg0 == -1) {
        if (var_a1 != NULL) {
            return (*(void **)((char *)var_a1 + 8));
        }

        return NULL;
    }
    if (var_a1 != NULL) {
    loop_4:
        temp_v0 = (*(void **)((char *)var_a1 + 8));
        var_a1 = (*(void **)((char *)var_a1 + 4));
        if ((*(int *)((char *)temp_v0 + 0x48)) != arg0) {
            if (var_a1 == NULL) {
                return NULL;
            }
            goto loop_4;
        }
        return temp_v0;
    }
    return NULL;
}

#ifdef __cplusplus
}
#endif

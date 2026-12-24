#include "game/file_task_funcs.h"
#include "game/libc_funcs.h"
#include "game/file_task_globals.h"

#define NULL 0

#ifdef __cplusplus
extern "C" {
#endif

void *FileTask_Find(int arg0)
{
    int temp_a0;
    void *temp_s3;
    void *var_s4;

    var_s4 = (*(void **)((char *)(&g_FileTaskList) + 4));
    if (var_s4 != &g_FileTaskList) {
    loop_2:
        temp_s3 = (*(void **)((char *)var_s4 + 0));
        temp_a0 = (*(int *)((char *)temp_s3 + 0x44));
        if ((temp_a0 == 0x32) || (temp_a0 == 0x33) || (strcmp((const char *)temp_s3, (const char *)arg0) != 0)) {
            var_s4 = (*(void **)((char *)var_s4 + 4));
            if (var_s4 == &g_FileTaskList) {
                return NULL;
            }
            goto loop_2;
        }
        return temp_s3;
    }
    return NULL;
}

#ifdef __cplusplus
}
#endif

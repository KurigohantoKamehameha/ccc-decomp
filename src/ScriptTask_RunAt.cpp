#include "game/script.h"
#include "game/render_task_funcs.h"
#include "game/script_funcs.h"
#include "game/script_task_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void ScriptTask_RunAt(void *arg0)
{
    int temp_a0;
    int temp_a0_2;
    int var_s2;
    int var_s3;
    void *temp_s1;

    temp_s1 = ((void *)((signed char *)arg0 + 0x50));
    RenderTask_DrawAll((int)temp_s1);
    temp_a0 = (*(int *)((char *)arg0 + 0x60));
    if (temp_a0 != 0) {
        Script_RunAt((Script *)temp_s1, (int *)temp_a0);
    }
    var_s3 = 0;
    var_s2 = 0;
    if (var_s3 < (*(int *)((char *)arg0 + 0xC8))) {
        do {
            temp_a0_2 = (*(int *)((char *)(((*(int *)((char *)arg0 + 0xCC)) + var_s2)) + 0x10));
            if (temp_a0_2 != 0) {
                Script_RunAt((Script *)temp_s1, (int *)temp_a0_2);
            }
            var_s3 += 1;
            var_s2 += 0xE0;
        } while (var_s3 < (*(int *)((char *)arg0 + 0xC8)));
    }
}

#ifdef __cplusplus
}
#endif

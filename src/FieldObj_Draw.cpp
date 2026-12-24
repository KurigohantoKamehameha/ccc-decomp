#include "game/funcs.h"
#include "game/script.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_ScriptContext;

void FieldObj_Draw(void *arg0)
{
    int temp_a0;
    int temp_a0_2;
    int var_s1;
    int var_s2;

    (*(void **)((char *)(&g_ScriptContext) + 0x18)) = arg0;
    (*(int *)((char *)(&g_ScriptContext) + 0xC)) = (int)(*(int *)((char *)arg0 + 0x1B8));
    temp_a0 = (*(int *)((char *)arg0 + 0x10));
    if (temp_a0 != 0) {
        Script_RunAt((Script *)arg0, (int *)temp_a0);
    }
    var_s2 = 0;
    var_s1 = 0;
    if (var_s2 < (*(int *)((char *)arg0 + 0x78))) {
        do {
            temp_a0_2 = (*(int *)((char *)(((*(int *)((char *)arg0 + 0x7C)) + var_s1)) + 0x10));
            if (temp_a0_2 != 0) {
                Script_RunAt((Script *)arg0, (int *)temp_a0_2);
            }
            var_s2 += 1;
            var_s1 += 0xE0;
        } while (var_s2 < (*(int *)((char *)arg0 + 0x78)));
    }
}

#ifdef __cplusplus
}
#endif

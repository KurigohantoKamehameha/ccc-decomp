#include "game/script.h"
#include "game/field_obj_funcs.h"
#include "game/script_funcs.h"
#include "game/script_context_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldObj_Draw(FieldObj *fieldObj)
{
    int temp_a0;
    int temp_a0_2;
    int var_s1;
    int var_s2;

    (*(void **)((char *)(&g_ScriptContext) + 0x18)) = fieldObj;
    (*(int *)((char *)(&g_ScriptContext) + 0xC)) = (int)(*(int *)((char *)fieldObj + 0x1B8));
    temp_a0 = (*(int *)((char *)fieldObj + 0x10));
    if (temp_a0 != 0) {
        Script_RunAt((Script *)fieldObj, (int *)temp_a0);
    }
    var_s2 = 0;
    var_s1 = 0;
    if (var_s2 < (*(int *)((char *)fieldObj + 0x78))) {
        do {
            temp_a0_2 = (*(int *)((char *)(((*(int *)((char *)fieldObj + 0x7C)) + var_s1)) + 0x10));
            if (temp_a0_2 != 0) {
                Script_RunAt((Script *)fieldObj, (int *)temp_a0_2);
            }
            var_s2 += 1;
            var_s1 += 0xE0;
        } while (var_s2 < (*(int *)((char *)fieldObj + 0x78)));
    }
}

#ifdef __cplusplus
}
#endif

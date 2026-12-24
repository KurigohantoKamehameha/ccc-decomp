#include "game/effect_slots_funcs.h"

#define NULL 0

#ifdef __cplusplus
extern "C" {
#endif
extern int g_EffectSlots;

void *EffectSlots_FindByKey2(int arg0, int arg1, int arg2, int arg3)
{
    int *var_a1;
    int var_a2;
    void *temp_v0;

    var_a2 = 0;
    var_a1 = &g_EffectSlots;
loop_1:
    temp_v0 = (*(void **)((char *)var_a1 + 4));
    if ((temp_v0 == NULL) || ((*(int *)((char *)temp_v0 + 0x164)) != arg0)) {
        var_a2 += 1;
        var_a1 += 4;
        if (var_a2 >= 0x24) {
            return NULL;
        }
        goto loop_1;
    }
    return temp_v0;
}

#ifdef __cplusplus
}
#endif

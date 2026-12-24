#include "game/look_at_npc_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int D_089AC944;

int LookAtNpc_FindInTable2(int arg0, int *arg1, int *arg2)
{
    int *var_a3;
    unsigned int var_t0;

    var_t0 = 0;
    var_a3 = &D_089AC944;
loop_1:
    var_t0 += 1;
    if (arg0 != (*(int *)((char *)var_a3 + 0xC))) {
        var_a3 += 4;
        if (var_t0 >= 6U) {
            return 0;
        }
        goto loop_1;
    }
    *arg1 = (*(int *)((char *)var_a3 + 0));
    *arg2 = (*(int *)((char *)var_a3 + 4));
    return 1;
}

#ifdef __cplusplus
}
#endif

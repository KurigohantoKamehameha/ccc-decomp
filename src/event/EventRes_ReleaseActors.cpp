#include "game/actor_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int FieldEffect_DeleteByTarget(int);

void EventRes_ReleaseActors(void *arg0)
{
    int temp_a0;
    int var_s1;
    void *var_s0;

    var_s1 = 0;
    var_s0 = arg0;
    do {
        temp_a0 = (*(int *)((char *)var_s0 + 0x2B90));
        if (temp_a0 >= 0) {
            FieldEffect_DeleteByTarget(Actor_FindById(temp_a0));
        }
        var_s1 += 1;
        var_s0 += 8;
    } while (var_s1 < 0xA);
}

#ifdef __cplusplus
}
#endif

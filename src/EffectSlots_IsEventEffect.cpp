#include "game/effect_slots_funcs.h"
#include "game/event_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int EffectSlots_IsEventEffect(void *arg0)
{
    int temp_v0;
    int var_s0;
    int var_v0;

    temp_v0 = Event_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_s0 = 0;
        if (Event_HasEffectFile((Event *)temp_v0, *(*(int **)((char *)arg0 + 8))) != 0) {
            var_s0 = 1;
        }
        var_v0 = var_s0;
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif

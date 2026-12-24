#include "game/actor.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void Actor_UpdateBusyState(void *);
s32 Actor_GetRuleAction(void *);
s32 Actor_GetMoveAction(void *);

s32 Actor_ChooseAction(Actor *actor)
{
    s32 var_v0;

    if (!(actor->flags & 0x100000)) {
        Actor_UpdateBusyState(actor);
    }
    var_v0 = Actor_GetRuleAction(actor);
    if ((var_v0 != -1) || (var_v0 = Actor_GetMoveAction(actor), (var_v0 != -1))) {
        return var_v0;
    }
    return -1;
}

#ifdef __cplusplus
}
#endif

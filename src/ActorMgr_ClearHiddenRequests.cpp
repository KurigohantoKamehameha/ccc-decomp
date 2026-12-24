#include "game/funcs.h"
#include "game/protos.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
extern M2C_UNK g_HiddenRequests;

void ActorMgr_ClearHiddenRequests(void) {
    void **temp_s2;
    void **var_a0;
    void *temp_s1;

    var_a0 = M2C_FIELD(&g_HiddenRequests, void ***, 4);
    if (var_a0 != &g_HiddenRequests) {
        do {
            temp_s1 = *var_a0;
            temp_s2 = M2C_FIELD(temp_s1, void ***, 0x10);
            DList_Remove(((void *)((s8 *)temp_s1 + 0xC)));
            Mem_Free(temp_s1);
            var_a0 = temp_s2;
        } while (var_a0 != &g_HiddenRequests);
    }
}

#ifdef __cplusplus
}
#endif

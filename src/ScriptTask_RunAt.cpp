#include "game/funcs.h"
#include "game/script.h"
typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef long long s64;
typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void RenderTask_DrawAll(void *);

void ScriptTask_RunAt(void *arg0)
{
    s32 temp_a0;
    s32 temp_a0_2;
    s32 var_s2;
    s32 var_s3;
    void *temp_s1;

    temp_s1 = ((void *)((s8 *)arg0 + 0x50));
    RenderTask_DrawAll(temp_s1);
    temp_a0 = M2C_FIELD(arg0, s32 *, 0x60);
    if (temp_a0 != 0) {
        Script_RunAt((Script *)temp_s1, (int *)temp_a0);
    }
    var_s3 = 0;
    var_s2 = 0;
    if (var_s3 < M2C_FIELD(arg0, s32 *, 0xC8)) {
        do {
            temp_a0_2 = M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xCC) + var_s2), s32 *, 0x10);
            if (temp_a0_2 != 0) {
                Script_RunAt((Script *)temp_s1, (int *)temp_a0_2);
            }
            var_s3 += 1;
            var_s2 += 0xE0;
        } while (var_s3 < M2C_FIELD(arg0, s32 *, 0xC8));
    }
}

#ifdef __cplusplus
}
#endif

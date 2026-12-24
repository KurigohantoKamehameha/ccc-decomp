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
extern M2C_UNK g_ScriptContext;

void FieldObj_Draw(void *arg0)
{
    s32 temp_a0;
    s32 temp_a0_2;
    s32 var_s1;
    s32 var_s2;

    M2C_FIELD(&g_ScriptContext, void **, 0x18) = arg0;
    M2C_FIELD(&g_ScriptContext, s32 *, 0xC) = (s32)M2C_FIELD(arg0, s32 *, 0x1B8);
    temp_a0 = M2C_FIELD(arg0, s32 *, 0x10);
    if (temp_a0 != 0) {
        Script_RunAt((Script *)arg0, (int *)temp_a0);
    }
    var_s2 = 0;
    var_s1 = 0;
    if (var_s2 < M2C_FIELD(arg0, s32 *, 0x78)) {
        do {
            temp_a0_2 = M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x7C) + var_s1), s32 *, 0x10);
            if (temp_a0_2 != 0) {
                Script_RunAt((Script *)arg0, (int *)temp_a0_2);
            }
            var_s2 += 1;
            var_s1 += 0xE0;
        } while (var_s2 < M2C_FIELD(arg0, s32 *, 0x78));
    }
}

#ifdef __cplusplus
}
#endif

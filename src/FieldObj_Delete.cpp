#include "game/funcs.h"
#include "game/protos.h"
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
M2C_UNK FixedPool_Return(s32, void *);
extern M2C_UNK g_ScriptContext;
extern s32 g_FieldObjPool;

void FieldObj_Delete(void *arg0)
{
    M2C_FIELD(&g_ScriptContext, void **, 0x18) = arg0;
    Script_Run((Script *)arg0);
    if (!(M2C_FIELD(arg0, s32 *, 0xEC) & 2)) {
        DList_Remove(((void *)((s8 *)arg0 + 0x230)));
    }
    FixedPool_Return(g_FieldObjPool, arg0);
}

#ifdef __cplusplus
}
#endif

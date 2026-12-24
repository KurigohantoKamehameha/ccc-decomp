#include "game/funcs.h"
#include "game/protos.h"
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
M2C_UNK DungeonSelect_SetState(void *, M2C_UNK *, M2C_UNK);
extern M2C_UNK D_089BC790;
extern s32 g_Sound;

void DungeonSelect_Unload(void *arg0)
{
    Layout_Release(((void *)((s8 *)arg0 + 0xB0)));
    Layout_Release(((void *)((s8 *)arg0 + 0x50)));
    File_Free(M2C_FIELD(arg0, s32 *, 0x300));
    Sound_FreeBank(g_Sound, 0xA);
    TexBank_Free(0x26C);
    ResTable_Remove(0x42E);
    LayoutRes_Unload(0x42F);
    LayoutRes_Unload(0x42E);
    DungeonSelect_SetState(((void *)((s8 *)arg0 + 0x110)), &D_089BC790, 0);
}

#ifdef __cplusplus
}
#endif

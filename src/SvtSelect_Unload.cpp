#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK FileRef_Free(M2C_UNK *);
M2C_UNK ResTable_Remove(M2C_UNK);
M2C_UNK SvtSelect_SetState(s32, M2C_UNK *, M2C_UNK);
extern M2C_UNK SvtSelect_Finish_method;
extern M2C_UNK g_SvtSelectText;

void SvtSelect_Unload(s32 arg0) {
    Layout_Release((void *)(arg0 + 0x50));
    TexBank_Free(0x296);
    ResTable_Remove(0x400);
    LayoutRes_Unload(0x402);
    FileRef_Free(&g_SvtSelectText);
    M2C_FIELD(&g_SvtSelectText, s32 *, 0) = 0;
    M2C_FIELD(&g_SvtSelectText, s32 *, 4) = 0;
    SvtSelect_SetState(arg0 + 0xB0, &SvtSelect_Finish_method, 0);
}

#ifdef __cplusplus
}
#endif

#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK FileRef_Free(M2C_UNK *);
M2C_UNK CharaAssets_Free();
M2C_UNK MenuIndicator_Release(s32);
M2C_UNK StatusMenu_ReleaseGauges(s32);
M2C_UNK StatusMenu_ReleaseServantGauges(s32);
M2C_UNK StatusMenu_ReleaseExtraPanel(s32);
M2C_UNK ResTable_Remove(M2C_UNK);
M2C_UNK StatusMenu_SetState(s32, M2C_UNK *, M2C_UNK);
extern M2C_UNK D_089BACF8;
extern M2C_UNK D_08B655B8;

void StatusMenu_Unload(s32 arg0) {
    CharaAssets_Free();
    StatusMenu_ReleaseGauges(arg0 + 0xB0);
    StatusMenu_ReleaseServantGauges(arg0 + 0x360);
    StatusMenu_ReleaseExtraPanel(arg0 + 0xB10);
    MenuIndicator_Release(arg0 + 0xF20);
    Layout_Release((void *)(arg0 + 0x50));
    FileRef_Free(&D_08B655B8);
    TexBank_Free(0x136);
    ResTable_Remove(0x407);
    LayoutRes_Unload(0x407);
    StatusMenu_SetState(arg0 + 0xF8C, &D_089BACF8, 0);
}

#ifdef __cplusplus
}
#endif

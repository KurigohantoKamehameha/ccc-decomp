#include "game/funcs.h"
#include "game/protos.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK CharaAssets_Delete();
M2C_UNK MainMenu_Release(M2C_UNK *);
M2C_UNK MainMenuPacks_Delete();
M2C_UNK SgPack_Delete();
extern M2C_UNK g_MainMenu;

void MainMenu_Unload(void) {
    SgPack_Delete();
    CharaAssets_Delete();
    MainMenuPacks_Delete();
    MainMenu_Release(&g_MainMenu);
    ResTable_Remove(0x40B);
    ResTable_Remove(0x40A);
    ResTable_Remove(0x41D);
    ResTable_Remove(0x41C);
    LayoutRes_Unload(0x40B);
    LayoutRes_Unload(0x40A);
    LayoutRes_Unload(0x41D);
    LayoutRes_Unload(0x41C);
    TexBank_Free(0x137);
    TexBank_Free(0x134);
    TexBank_Free(0x12C);
}

#ifdef __cplusplus
}
#endif

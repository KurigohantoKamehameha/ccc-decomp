#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK BattleBgm_FreeTable();
M2C_UNK Dialog_Unload();
M2C_UNK MainMenu_Unload();
M2C_UNK Number_Delete();
M2C_UNK func_088E1624();
M2C_UNK Field_ReleaseLists();
M2C_UNK Field_ReleaseParamList();
extern s32 g_CameraParams;

void Game_ReleaseAll(void) {
    func_088E1624();
    Dialog_Unload();
    Number_Delete();
    MainMenu_Unload();
    File_Free(g_CameraParams);
    ParamTables_Free();
    BattleBgm_FreeTable();
    Field_ReleaseParamList();
    Field_ReleaseLists();
}

#ifdef __cplusplus
}
#endif

#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int BattleBgm_FreeTable();
int Dialog_Unload();
int MainMenu_Unload();
int Number_Delete();
int Game_ReleaseAllStub();
int Field_ReleaseLists();
int Field_ReleaseParamList();
extern int g_CameraParams;

void Game_ReleaseAll(void)
{
    Game_ReleaseAllStub();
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

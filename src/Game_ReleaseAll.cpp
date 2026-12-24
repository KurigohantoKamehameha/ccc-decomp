#include "game/battle_bgm_funcs.h"
#include "game/dialog_funcs.h"
#include "game/field_funcs.h"
#include "game/file_funcs.h"
#include "game/game_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/number_funcs.h"
#include "game/param_tables_funcs.h"
#include "game/camera_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void Game_ReleaseAll(void)
{
    Game_ReleaseAllStub();
    Dialog_Unload();
    Number_Delete();
    MainMenu_Unload();
    File_Free((void *)g_CameraParams);
    ParamTables_Free();
    BattleBgm_FreeTable();
    Field_ReleaseParamList();
    Field_ReleaseLists();
}

#ifdef __cplusplus
}
#endif

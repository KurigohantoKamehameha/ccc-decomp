#include "game/save.h"
#include "game/battle_bgm_funcs.h"
#include "game/chara_table_funcs.h"
#include "game/dialog_funcs.h"
#include "game/field_funcs.h"
#include "game/file_funcs.h"
#include "game/game_funcs.h"
#include "game/game_state_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/number_funcs.h"
#include "game/param_tables_funcs.h"
#include "game/save_funcs.h"
#include "game/script_context_funcs.h"
#include "game/script_funcs.h"
#include "game/camera_globals.h"
#include "game/script_context_globals.h"

typedef struct Init {
    void *persistent, *save, *state;
    char pad0C[0x10];
    int f1C;
    char gap20[0x70];
    int f90;
    unsigned char f94;
} Init;

extern const char s_cmn_init_dat[1];

void Game_LoadInitData(void)
{
    Init *init;
    Save *save;
    Save_Reset();
    GameState_Reset();
    init = &g_ScriptContext;
    save = &g_Save;
    init->f94 = 0;
    int *persistent = &save->config.messageSpeed;
    init->save = save;
    g_ScriptContext.persistent = persistent;
    init->state = ((char *)&g_GameState);
    init->f1C = 0;
    init->f90 = -1;
    Script_SetMemRefHandler(ScriptContext_GetVarPtr);
    g_CameraParams = File_Load(s_cmn_init_dat, 0, 0, -1, 0, 0);
    Field_LoadLists();
    Field_LoadParamList();
    BattleBgm_LoadTable();
    CharaTable_Load();
    ParamTables_Load();
    MainMenu_LoadAssets();
    Number_Create();
    Dialog_LoadAssets();
    Game_LoadInitDataStub();
}

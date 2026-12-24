#include "game/funcs.h"
typedef struct { char pad[0x40]; int persistent; } Save;
typedef struct {
    void *persistent, *save, *state;
    char pad0C[0x10]; int f1C; char gap20[0x70]; int f90; unsigned char f94;
} Init;
extern Init g_ScriptContext;
extern Save g_Save;
extern char g_GameState[1];
extern const char s_cmn_init_dat[1];
extern void *g_CameraParams;
extern void Save_Reset(void), GameState_Reset(void), ScriptContext_GetVarPtr(void);
extern void Script_SetMemRefHandler(void (*)(void));
extern void ParamTables_Load(void), MainMenu_LoadAssets(void), Number_Create(void), Dialog_LoadAssets(void), func_088E161C(void);
void Game_LoadInitData(void)
{
    Init *init;
    Save *save;
    Save_Reset();
    GameState_Reset();
    init = &g_ScriptContext;
    save = &g_Save;
    init->f94 = 0;
    int *persistent = &save->persistent;
    init->save = save;
    g_ScriptContext.persistent = persistent;
    init->state = g_GameState;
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
    func_088E161C();
}

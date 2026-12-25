#include "game/area_shape_funcs.h"
#include "game/battle_bgm_funcs.h"
#include "game/battle_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_funcs.h"
#include "game/chara_ids.h"
#include "game/chara_pack_funcs.h"
#include "game/chara_table_funcs.h"
#include "game/common_ui_funcs.h"
#include "game/debug_funcs.h"
#include "game/dialog_funcs.h"
#include "game/dungeon_next_funcs.h"
#include "game/edram_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/event_funcs.h"
#include "game/event_ui_funcs.h"
#include "game/field_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/file_funcs.h"
#include "game/file_sys_funcs.h"
#include "game/file_task_funcs.h"
#include "game/font_funcs.h"
#include "game/frame_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/game_flow_funcs.h"
#include "game/game_funcs.h"
#include "game/game_globals.h"
#include "game/game_state_funcs.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_funcs.h"
#include "game/install_notice_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/mem_funcs.h"
#include "game/number_funcs.h"
#include "game/pad.h"
#include "game/param_tables_funcs.h"
#include "game/party_funcs.h"
#include "game/play_time_funcs.h"
#include "game/power_funcs.h"
#include "game/prim_task_funcs.h"
#include "game/save.h"
#include "game/save_funcs.h"
#include "game/screen_filter_funcs.h"
#include "game/script_context_funcs.h"
#include "game/script_context_globals.h"
#include "game/script_funcs.h"
#include "game/skill_icon_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/str_funcs.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/time_icon_funcs.h"

extern "C" {
extern char D_08A29678[1];
extern char D_08A29688[1];
extern char D_08A29698[1];
extern char D_08A296AC[1];
extern char D_08A296C0[1];
extern char D_08A296D4[1];
int sceKernelDelayThread(int);
int sceKernelExitGame(void);
void sceKernelChangeCurrentThreadAttr(int, int);
int sceKernelCreateCallback(const char *, void (*)(void), void *);
void sceKernelRegisterExitCallback(int);
void sceImposeSetLanguageMode(int, int);
void sceRtcGetCurrentClockLocalTime(void *);
extern char D_08A21158[1];
extern char D_08A21160[1];
extern const char D_08A2117C[];
void func_08988230(void);
int Pak_Request(const char *, unsigned, int, void *(*)(int, int), void (*)(void *));
int Pak_PendingCount(void);
int sceKernelCheckCallback(void);
void Game_LoadInitData(void);
void Game_Frame(void);
}

extern "C" {
int func_08806D18(void)
{
    int r = 0;
    if (Event_IsActive())
        return 0;
    if (g_GameState.pauseMode)
        return 0;
    if (Field_HasFlag(0x400) || Field_HasFlag(0x40000))
        r = 1;
    if (Party_IsDown()) {
        Field_SetFlag(0x4000);
        r = 1;
    }
    return r;
}
}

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
    init = (Init *)&g_ScriptContext;
    save = &g_Save;
    init->f94 = 0;
    int *persistent = &save->config.messageSpeed;
    init->save = save;
    g_ScriptContext.persistent = persistent;
    init->state = ((char *)&g_GameState);
    init->f1C = 0;
    init->f90 = -1;
    Script_SetMemRefHandler((int)ScriptContext_GetVarPtr);
    g_CameraParams = (CameraParams *)File_Load(s_cmn_init_dat, 0, 0, -1, 0, 0);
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

unsigned int Game_OnPowerEvent(unsigned int param_1, unsigned int param_2)
{
    if ((param_2 & 0x10000) != 0) {
        Battle_RequestSuspend();
    }
    if ((param_2 & 0x40000) != 0) {
        Battle_RequestResume();
    }
    return 0;
}

static inline int HasFlag(void *v, const char *s, unsigned char n)
{
    return Str_InList((const char *)v, (const char **)s, n);
}

int Game_PickFileHeap(void *v)
{
    switch (g_Save.playerId) {
    case 0:
        if (HasFlag(v, D_08A29678, 4))
            return 4;
        break;
    case 1:
        if (HasFlag(v, D_08A29688, 4))
            return 4;
        break;
    }
    switch (g_Save.servantId) {
    case CHARA_SABER:
        if (HasFlag(v, D_08A29698, 5))
            return 5;
        break;
    case CHARA_ARCHER:
        if (HasFlag(v, D_08A296AC, 5))
            return 5;
        break;
    case CHARA_CASTER:
        if (HasFlag(v, D_08A296C0, 5))
            return 5;
        break;
    case CHARA_GILGAMESH:
        if (HasFlag(v, D_08A296D4, 4))
            return 5;
        break;
    }
    return 3;
}

void Game_LoadInitDataStub(void)
{
}

void Game_ReleaseAllStub(void)
{
}

int Game_IsCatchUpStep(void)
{
    return g_CatchUpStep;
}

void Game_SetCatchUpStep(int v)
{
    g_CatchUpStep = v;
}

void Game_FrameStub(void)
{
}

int Game_Exit(void)
{
    if (g_GameRunning) {
        if (g_Sound)
            Sound_SilenceStreams((Sound *)g_Sound);
        if (Sound_IsStreamPlaying((Sound *)g_Sound, 0) || Sound_IsStreamPlaying((Sound *)g_Sound, 1)) {
            while (Sound_IsStreamPlaying((Sound *)g_Sound, 0) || Sound_IsStreamPlaying((Sound *)g_Sound, 1))
                sceKernelDelayThread(10000);
        }
        FileTask_CloseLoader();
        criFs_FinalizeLibrary();
    }
    sceKernelExitGame();
    return 0;
}

void Game_SetSuspended(unsigned char x)
{
    g_GameSuspended = x;
}

struct S1 {
    char pad[0x19C90];

    S1() { Sound_Ctor((Sound *)this); }
};

struct S2 {
    char pad[0x48];

    S2() { Task_Ctor((Task *)this, 0); }
};

struct S3 {
    char pad[0x50];

    S3() { SystemDialog_Ctor((SystemDialog *)this); }
};

struct S4 {
    char pad[0x590];

    S4() { GameCamera_Ctor((GameCamera *)this); }
};

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

void Game_InitSystem(void)
{
    unsigned int tm[4];
    sceKernelChangeCurrentThreadAttr(0, 0x4000);
    sceKernelRegisterExitCallback(sceKernelCreateCallback(D_08A21158, (void (*)())Game_Exit, 0));
    sceImposeSetLanguageMode(0, 0);
    Mem_InitHeaps();
    Mem_InitHeapsStub();
    Power_RegisterCallback();
    Debug_SetPrintHook((void (*)())Game_OnPowerEvent);
    FileSys_Init();
    File_SetHeapPicker(Game_PickFileHeap);
    FileTask_InitQueue();
    Gfx_Init();
    new S1;
    g_RootTask = (Task *)(new S2);
    GfxCmd_Init(0x40000, 5, 0x10);
    LayoutRes_InitTable();
    g_SystemDialog = (SystemDialog *)(new S3);
    InstallNotice_Create();
    g_Camera = (GameCamera *)(new S4);
    AreaShape_InitList();
    Chara_InitDataList();
    CharaPack_CreateEntries();
    FieldObj_InitLists();
    PrimTask_Create();
    EffectSystem_Init(0, 0);
    EffectSystem_SetFlag10(1);
    EffectSystem_SetWorkBuffer((int)Edram_New(0x10000, D_08A21160, 0x16E));
    sceRtcGetCurrentClockLocalTime(tm);
    srand(tm[3]);
    ScreenFilter_Clear();
    (*(char *)&g_GameRunning) = 1;
    GameFlow_Init();
}

void Frame_Begin(void);
void GameFlow_UpdateCurrent(void);
int Gfx_GetLostFrames(void);
void Pad_Update(Pad *);
void Game_SetCatchUpStep(int);
void CharaPack_UpdateAll(void);
void Task_RunAll(void *, int);
void EffectSystem_Update(float);
void GfxCmd_ResetLists(void);
void Gfx_ClearLostFrames(void);
void GameCamera_ApplyViewport(void *, int);
void Game_FrameStub(void);
void Frame_End(void);

void Game_Frame(void)
{
    Frame_Begin();
    GameFlow_UpdateCurrent();
    if (Gfx_GetLostFrames() < 2) {
        Pad_Update(&g_Pad);
        Game_SetCatchUpStep(0);
        CharaPack_UpdateAll();
        Task_RunAll(g_RootTask, 0);
        EffectSystem_Update(1.0f);
    } else {
        int i;
        for (i = 0; i < 2; i++) {
            Pad_Update(&g_Pad);
            Game_SetCatchUpStep(1 - i);
            GfxCmd_ResetLists();
            CharaPack_UpdateAll();
            Task_RunAll(g_RootTask, 0);
        }
        EffectSystem_Update(2.0f);
        Gfx_ClearLostFrames();
    }
    if (g_Camera)
        GameCamera_ApplyViewport(g_Camera, 0);
    Task_RunAll(g_RootTask, 1);
    Game_FrameStub();
    Frame_End();
}

void Game_Main(void)
{
    func_08988230();
    Game_InitSystem();
    Pak_Request(D_08A2117C, 2, -1, 0, 0);
    while (Pak_PendingCount()) {
        FileTask_Update();
        sceKernelDelayThread(10000);
        sceKernelCheckCallback();
    }
    Font_Init();
    Game_LoadInitData();
    LoadScreen_LoadAssets();
    EventUI_Create();
    CommonUi_Load();
    TimeIcon_Create();
    DungeonNext_Create();
    SkillIcon_Create();
    while (true) {
        if (g_GameSuspended)
            Frame_Run();
        else
            Game_Frame();
        Sound_Update((Sound *)g_Sound);
        FileTask_Update();
        PlayTime_Tick();
        sceKernelCheckCallback();
    }
}

struct Cfg {
    char p[6160];
    int a, b;
    float c;
    int d, e, f, g, h, i, j;
};

extern "C" {
extern Cfg D_08B6CE50;

extern void func_0896C9EC(void)
{
    D_08B6CE50.d = 10;
    D_08B6CE50.e = 252;
    D_08B6CE50.f = 7;
    D_08B6CE50.g = 200;
    D_08B6CE50.h = 0xFFFF00;
    D_08B6CE50.i = 0xFF0000;
    D_08B6CE50.j = 30;
    D_08B6CE50.a = 0;
    D_08B6CE50.b = 0;
    D_08B6CE50.c = 0.0f;
}
}

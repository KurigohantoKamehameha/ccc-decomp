#include "game/chara_pack_funcs.h"
#include "game/file_sys_funcs.h"
#include "game/game_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/file_task_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/debug_funcs.h"
#include "game/screen_filter_funcs.h"
#include "game/gfx_cmd_funcs.h"
#include "game/mem_funcs.h"
#include "game/gfx_funcs.h"
#include "game/prim_task_funcs.h"
#include "game/power_funcs.h"
#include "game/chara_funcs.h"
#include "game/install_notice_funcs.h"
#include "game/libc_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/edram_funcs.h"
#include "game/game_flow_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/file_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/sound_funcs.h"
#include "game/system_dialog_funcs.h"
#include "game/task_funcs.h"
#include "game/camera_globals.h"
#include "game/game_globals.h"
#include "game/system_dialog_globals.h"
#include "game/task_globals.h"
extern "C" {
void sceKernelChangeCurrentThreadAttr(int, int);
int sceKernelCreateCallback(const char *, void (*)(void), void *);
void sceKernelRegisterExitCallback(int);
void sceImposeSetLanguageMode(int, int);
void sceRtcGetCurrentClockLocalTime(void *);
extern char D_08A21158[1];
extern char D_08A21160[1];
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

static inline void *operator new(unsigned int sz)
{
    return Mem_New(sz);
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

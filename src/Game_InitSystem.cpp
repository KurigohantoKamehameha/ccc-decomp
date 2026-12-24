#include "game/funcs.h"
extern "C" {
void sceKernelChangeCurrentThreadAttr(int, int);
int sceKernelCreateCallback(const char *, void (*)(void), void *);
void sceKernelRegisterExitCallback(int);
void sceImposeSetLanguageMode(int, int);
void Mem_InitHeapsStub(void);
void Power_RegisterCallback(void);
void Debug_SetPrintHook(void (*)(void));
void Game_OnPowerEvent(void);
void FileSys_Init(void);
void File_SetHeapPicker(int (*)(void *));
int Game_PickFileHeap(void *);
void FileTask_InitQueue(void);
void Gfx_Init(void);
void Sound_Ctor(void *);
void GfxCmd_Init(int, int, int);
void LayoutRes_InitTable(void);
void SystemDialog_Ctor(void *);
void InstallNotice_Create(void);
void GameCamera_Ctor(void *);
void AreaShape_InitList(void);
void Chara_InitDataList(void);
void CharaPack_CreateEntries(void);
void FieldObj_InitLists(void);
void PrimTask_Create(void);
void EffectSystem_Init(int, int);
void EffectSystem_SetFlag10(int);
void *Edram_New(int, const char *, int);
void EffectSystem_SetWorkBuffer(void *);
void sceRtcGetCurrentClockLocalTime(void *);
void srand(unsigned int);
void ScreenFilter_Clear(void);
void GameFlow_Init(void);
void Game_Exit(void);
extern char D_08A21158[1];
extern char D_08A21160[1];
extern void *g_RootTask;
extern void *g_SystemDialog;
extern void *g_Camera;
extern char g_GameRunning;
}

struct S1 {
    char pad[0x19C90];

    S1() { Sound_Ctor(this); }
};

struct S2 {
    char pad[0x48];

    S2() { Task_Ctor(this, 0); }
};

struct S3 {
    char pad[0x50];

    S3() { SystemDialog_Ctor(this); }
};

struct S4 {
    char pad[0x590];

    S4() { GameCamera_Ctor(this); }
};

static inline void *operator new(unsigned int sz)
{
    return Mem_New(sz);
}

extern "C" void Game_InitSystem(void)
{
    unsigned int tm[4];
    sceKernelChangeCurrentThreadAttr(0, 0x4000);
    sceKernelRegisterExitCallback(sceKernelCreateCallback(D_08A21158, Game_Exit, 0));
    sceImposeSetLanguageMode(0, 0);
    Mem_InitHeaps();
    Mem_InitHeapsStub();
    Power_RegisterCallback();
    Debug_SetPrintHook(Game_OnPowerEvent);
    FileSys_Init();
    File_SetHeapPicker(Game_PickFileHeap);
    FileTask_InitQueue();
    Gfx_Init();
    new S1;
    g_RootTask = new S2;
    GfxCmd_Init(0x40000, 5, 0x10);
    LayoutRes_InitTable();
    g_SystemDialog = new S3;
    InstallNotice_Create();
    g_Camera = new S4;
    AreaShape_InitList();
    Chara_InitDataList();
    CharaPack_CreateEntries();
    FieldObj_InitLists();
    PrimTask_Create();
    EffectSystem_Init(0, 0);
    EffectSystem_SetFlag10(1);
    EffectSystem_SetWorkBuffer(Edram_New(0x10000, D_08A21160, 0x16E));
    sceRtcGetCurrentClockLocalTime(tm);
    srand(tm[3]);
    ScreenFilter_Clear();
    g_GameRunning = 1;
    GameFlow_Init();
}

extern "C" {
extern const char D_08A2117C[];
extern unsigned char g_GameSuspended;
extern void *g_Sound;
void func_08988230(void);
void Game_InitSystem(void);
int Pak_Request(const char *, unsigned, int, void *(*)(int, int), void (*)(void *));
int Pak_PendingCount(void);
void FileTask_Update(void);
int sceKernelDelayThread(int);
int sceKernelCheckCallback(void);
void Font_Init(void);
void Game_LoadInitData(void);
void LoadScreen_LoadAssets(void);
void EventUI_Create(void);
void CommonUi_Load(void);
void TimeIcon_Create(void);
void DungeonNext_Create(void);
void SkillIcon_Create(void);
void Frame_Run(void);
void Game_Frame(void);
void Sound_Update(void *);
void PlayTime_Tick(void);
}

extern "C" void Game_Main(void)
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
        Sound_Update(g_Sound);
        FileTask_Update();
        PlayTime_Tick();
        sceKernelCheckCallback();
    }
}

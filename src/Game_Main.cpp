extern "C" { extern const char D_08A2117C[]; extern unsigned char D_08A2B659; extern void *g_Sound; void func_08988230(void); void Game_InitSystem(void); int Pak_Request(const char *, unsigned, int, void *(*)(int, int), void (*)(void *)); int Pak_PendingCount(void); void FileTask_Update(void); int sceKernelDelayThread(int); int sceKernelCheckCallback(void); void Font_Init(void); void Game_LoadInitData(void); void LoadScreen_LoadAssets(void); void func_08878578(void); void func_08804058(void); void func_088A2F64(void); void func_08893940(void); void func_0888E6E0(void); void Frame_Run(void); void Game_Frame(void); void Sound_Update(void *); void PlayTime_Tick(void); }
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
    func_08878578();
    func_08804058();
    func_088A2F64();
    func_08893940();
    func_0888E6E0();
    while (true) {
        if (D_08A2B659) Frame_Run();
        else Game_Frame();
        Sound_Update(g_Sound);
        FileTask_Update();
        PlayTime_Tick();
        sceKernelCheckCallback();
    }
}

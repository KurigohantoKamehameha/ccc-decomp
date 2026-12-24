extern "C" char g_GameFlow[1];
extern "C" char D_08A2B520[1];
extern "C" void GameFlow_Ctor(void *);
extern "C" void __record_needed_destruction(void *);

extern "C" void GameFlow_InitGlobal(void)
{
    GameFlow_Ctor(g_GameFlow);
    __record_needed_destruction(D_08A2B520);
}

extern "C" char g_GameFlow[];
extern "C" int GameFlow_Update(void *);

extern "C" void GameFlow_UpdateCurrent(void)
{
    GameFlow_Update(g_GameFlow);
}

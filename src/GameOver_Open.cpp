extern "C" void *g_GameOver;
extern "C" void GameOver_RequestPack(void *);

extern "C" void GameOver_Open(void)
{
    if (g_GameOver)
        GameOver_RequestPack(g_GameOver);
}

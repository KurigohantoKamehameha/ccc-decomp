extern "C" void *g_GameOver;
extern "C" void GameOver_ReleasePack(void *);

extern "C" void GameOver_Close(void)
{
    if (g_GameOver)
        GameOver_ReleasePack(g_GameOver);
}

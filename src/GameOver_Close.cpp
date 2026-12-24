extern "C" void *g_GameOver;
extern "C" void GameOver_ReleasePack(void *);

extern "C" void GameOver_Close(int arg0, int arg1, int arg2, int arg3)
{
    if (g_GameOver)
        GameOver_ReleasePack(g_GameOver);
}

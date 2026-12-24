extern "C" void *g_GameOver;
extern "C" int GameOver_LoadIfReady(void *);

extern "C" int GameOver_UpdateOpen(void)
{
    if (g_GameOver)
        return GameOver_LoadIfReady(g_GameOver);
    return 0;
}

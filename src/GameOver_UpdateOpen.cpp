extern "C" void *g_GameOver;
extern "C" int GameOver_LoadIfReady(void *);

extern "C" int GameOver_UpdateOpen(int arg0, int arg1, int arg2, int arg3)
{
    if (g_GameOver)
        return GameOver_LoadIfReady(g_GameOver);
    return 0;
}

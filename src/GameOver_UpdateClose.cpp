extern "C" void *g_GameOver;
extern "C" int GameOver_IsReleased(void *);

extern "C" int GameOver_UpdateClose(void)
{
    if (g_GameOver)
        return GameOver_IsReleased(g_GameOver);
    return 0;
}

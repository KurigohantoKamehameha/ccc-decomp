extern "C" unsigned char g_GameSuspended;

extern "C" void Game_SetSuspended(unsigned char x)
{
    g_GameSuspended = x;
}

extern "C" int GameOver_UpdateOpen(int, int, int, int);

extern "C" int GameOverState_UpdateOpen(int a, int b, int c, int d)
{
    if (GameOver_UpdateOpen(a, b, c, d))
        return 1;
    return 0;
}

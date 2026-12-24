extern "C" int GameOver_Close(int, int, int, int);

extern "C" int GameOverState_Close(int a, int b, int c, int d)
{
    return GameOver_Close(a, b, c, d);
}

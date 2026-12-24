extern "C" int TitleScene_UpdateOpen(int, int, int, int);

extern "C" int TitleState_UpdateOpen(int a, int b, int c, int d)
{
    if (TitleScene_UpdateOpen(a, b, c, d))
        return 1;
    return 0;
}

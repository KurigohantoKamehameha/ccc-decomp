extern "C" int TitleScene_Close(int, int, int, int);

extern "C" int TitleState_Close(int a, int b, int c, int d)
{
    return TitleScene_Close(a, b, c, d);
}

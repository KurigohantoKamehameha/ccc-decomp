extern "C" int FieldScreen_IsFadeDone(int, int, int, int);

extern "C" int ScreenFx_IsFadeDone(int a, int b, int c, int d)
{
    return FieldScreen_IsFadeDone(a, b, c, d);
}

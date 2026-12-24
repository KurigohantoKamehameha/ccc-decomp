extern "C" int FieldScreen_IsFieldFadeDone(int, int, int, int);

extern "C" int ScreenFx_IsFieldFadeDone(int a, int b, int c, int d)
{
    return FieldScreen_IsFieldFadeDone(a, b, c, d);
}

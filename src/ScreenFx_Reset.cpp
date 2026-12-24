extern "C" int FieldScreen_ResetState(int, int, int, int);

extern "C" int ScreenFx_Reset(int a, int b, int c, int d)
{
    return FieldScreen_ResetState(a, b, c, d);
}

extern "C" int FieldScreen_ResetState(int, int, int, int);

extern "C" void ScreenFx_Reset(int a, int b, int c, int d)
{
    FieldScreen_ResetState(a, b, c, d);
}

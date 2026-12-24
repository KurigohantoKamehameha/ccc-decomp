extern "C" int FieldScreen_GetBarModePtr(int, int, int, int);

extern "C" int ScreenFx_GetBarModePtr(int a, int b, int c, int d)
{
    return FieldScreen_GetBarModePtr(a, b, c, d);
}

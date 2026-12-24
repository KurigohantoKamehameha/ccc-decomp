extern "C" int FieldScreen_GetScriptVar15Ptr(int, int, int, int);

extern "C" int ScreenFx_GetScriptVar15Ptr(int a, int b, int c, int d)
{
    return FieldScreen_GetScriptVar15Ptr(a, b, c, d);
}

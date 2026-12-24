extern "C" int FieldScreen_GetScriptVar14Ptr(int, int, int, int);

extern "C" int ScreenFx_GetScriptVar14Ptr(int a, int b, int c, int d)
{
    return FieldScreen_GetScriptVar14Ptr(a, b, c, d);
}

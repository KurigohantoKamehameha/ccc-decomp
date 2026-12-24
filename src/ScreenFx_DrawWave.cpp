extern "C" int FieldScreen_DrawWave(int, int, int, int);

extern "C" int ScreenFx_DrawWave(int a, int b, int c, int d)
{
    return FieldScreen_DrawWave(a, b, c, d);
}

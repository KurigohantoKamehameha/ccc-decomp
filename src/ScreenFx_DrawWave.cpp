extern "C" int FieldScreen_DrawWave(int, int, int, int);

extern "C" void ScreenFx_DrawWave(int a, int b, int c, int d)
{
    FieldScreen_DrawWave(a, b, c, d);
}

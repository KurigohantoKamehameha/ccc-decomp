extern "C" {
extern float g_ScreenCenter[3];
extern float g_LayoutTextOffsetY;
extern float g_LayoutTextScale[2];

void Layout_InitGlobals(void)
{
    g_ScreenCenter[0] = 240.0f;
    g_ScreenCenter[1] = 136.0f;
    g_ScreenCenter[2] = 0.0f;
    g_LayoutTextOffsetY = 7.5f;
    g_LayoutTextScale[0] = 15.0f;
    g_LayoutTextScale[1] = 15.0f;
}
}

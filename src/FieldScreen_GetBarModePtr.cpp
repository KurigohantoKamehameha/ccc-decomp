extern "C" char g_ScreenBars[];

extern "C" void *FieldScreen_GetBarModePtr(void)
{
    return g_ScreenBars;
}

extern "C" char g_ScreenBars[];

extern "C" void *FieldScreen_GetBarModePtr(int arg0, int arg1, int arg2, int arg3)
{
    return g_ScreenBars;
}

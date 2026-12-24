extern "C" int FieldScreen_GetBarModePtr();

extern "C" int ScreenFx_GetBarModePtr(void)
{
    return FieldScreen_GetBarModePtr();
}

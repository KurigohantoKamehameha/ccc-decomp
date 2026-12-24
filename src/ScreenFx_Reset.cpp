extern "C" int FieldScreen_ResetState();

extern "C" void ScreenFx_Reset(void)
{
    FieldScreen_ResetState();
}

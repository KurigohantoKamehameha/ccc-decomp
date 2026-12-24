extern "C" int FieldScreen_SetFilterOn(int);

extern "C" void ScreenFx_SetFilterOn(int p0)
{
    FieldScreen_SetFilterOn((p0 & 0xFF));
}

extern "C" int FieldScreen_SetFilterOn(int);

extern "C" int ScreenFx_SetFilterOn(int p0)
{
    int r0 = FieldScreen_SetFilterOn((p0 & 0xFF));
    return r0;
}

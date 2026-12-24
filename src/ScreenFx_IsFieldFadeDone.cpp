extern "C" int FieldScreen_IsFieldFadeDone();

extern "C" int ScreenFx_IsFieldFadeDone(void)
{
    return FieldScreen_IsFieldFadeDone();
}

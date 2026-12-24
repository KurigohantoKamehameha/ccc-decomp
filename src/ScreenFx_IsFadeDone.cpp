extern "C" int FieldScreen_IsFadeDone();

extern "C" int ScreenFx_IsFadeDone(void)
{
    return FieldScreen_IsFadeDone();
}

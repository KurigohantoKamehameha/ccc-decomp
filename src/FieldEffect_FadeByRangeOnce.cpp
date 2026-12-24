extern "C" int FieldEffect_UpdateFadeRange();

extern "C" int FieldEffect_FadeByRangeOnce(void)
{
    FieldEffect_UpdateFadeRange();
    return 0x1;
}

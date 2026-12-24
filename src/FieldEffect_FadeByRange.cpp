extern "C" int FieldEffect_UpdateFadeRange(int, int, int, int);

extern "C" int FieldEffect_FadeByRange(int a, int b, int c, int d)
{
    return FieldEffect_UpdateFadeRange(a, b, c, d);
}

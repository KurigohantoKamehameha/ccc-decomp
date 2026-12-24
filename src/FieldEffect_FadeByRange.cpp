extern "C" int FieldEffect_UpdateFadeRange(int, int, int, int);

extern "C" void FieldEffect_FadeByRange(int a, int b, int c, int d)
{
    FieldEffect_UpdateFadeRange(a, b, c, d);
}

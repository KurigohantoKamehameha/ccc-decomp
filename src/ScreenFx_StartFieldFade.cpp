extern "C" int FieldScreen_StartFieldFade(int, int, int);

extern "C" int ScreenFx_StartFieldFade(int a, int b, int c)
{
    return FieldScreen_StartFieldFade(a, b, c);
}

extern "C" void HudText_Clear(void *, int, int, int);

extern "C" void *HudText_Ctor(void *text, int b, int c, int d)
{
    HudText_Clear(text, b, c, d);
    return text;
}

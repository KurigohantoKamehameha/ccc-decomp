extern "C" void HudText_Clear(void*, int, int, int);
extern "C" void *HudText_Ctor(void *p, int b, int c, int d)
{
    HudText_Clear(p, b, c, d);
    return p;
}

extern "C" void sceGuTexFilter(int, int);

extern "C" void Gfx_SetNearestFilter(void)
{
    sceGuTexFilter(0, 0);
}

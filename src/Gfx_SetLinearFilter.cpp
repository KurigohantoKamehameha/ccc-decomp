extern "C" void sceGuTexFilter(int, int);

extern "C" void Gfx_SetLinearFilter(void)
{
    sceGuTexFilter(1, 1);
}

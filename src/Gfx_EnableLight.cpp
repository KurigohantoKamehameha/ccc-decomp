extern "C" void sceGuEnable(int);
extern "C" void sceGuDisable(int);

extern "C" void Gfx_EnableLight(unsigned char n, unsigned char on)
{
    int s = 0xB;
    if (n == 1)
        s = 0xC;
    else if (n == 2)
        s = 0xD;
    else if (n == 3)
        s = 0xE;
    if (on)
        sceGuEnable(s);
    else
        sceGuDisable(s);
}

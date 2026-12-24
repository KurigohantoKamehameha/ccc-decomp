extern "C" void *memset(void *, int, unsigned int);

extern "C" void *Palette256x32_Ctor(void *p)
{
    memset(p, -1, 0x400);
    return p;
}

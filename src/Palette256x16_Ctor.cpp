extern "C" void *memset(void *, int, unsigned int);

extern "C" void *Palette256x16_Ctor(void *p)
{
    memset(p, -1, 0x200);
    return p;
}

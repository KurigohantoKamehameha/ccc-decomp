extern "C" void *memset(void *, int, unsigned int);

extern "C" void *Palette16x16_Ctor(void *p)
{
    memset(p, -1, 0x20);
    return p;
}

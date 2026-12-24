extern "C" void *memset(void *, int, unsigned int);

extern "C" void *Palette16x32_Ctor(void *p)
{
    memset(p, -1, 0x40);
    return p;
}

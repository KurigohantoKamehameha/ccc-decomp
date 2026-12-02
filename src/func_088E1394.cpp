extern "C" void memset(void *, int, int);

extern "C" int *func_088E1394(int *p)
{
    p[0] = 0;
    memset(p + 1, 0, 0x7C);
    return p;
}

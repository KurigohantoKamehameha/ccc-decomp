extern "C" void func_088E1B34(void *);

extern "C" void func_088E1368(void *p, int flag)
{
    if (p && (flag & 1))
        func_088E1B34(p);
}

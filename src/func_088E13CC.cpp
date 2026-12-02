extern "C" void func_088E1B34(void *);

extern "C" void func_088E13CC(void *p, int flag)
{
    if (p && (flag & 1))
        func_088E1B34(p);
}

/* 0x088E13CC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Deleting destructor, same shape as func_088E1368. */
extern "C" void func_088E1B34(void *); /* operator delete */

extern "C" void func_088E13CC(void *p, int flag)
{
    if (p && (flag & 1))
        func_088E1B34(p);
}

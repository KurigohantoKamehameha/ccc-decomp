/* 0x088E1368 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Deleting destructor of a class with a trivial destructor (EDG pattern): free if asked. */
extern "C" void func_088E1B34(void *); /* operator delete */

extern "C" void func_088E1368(void *p, int flag)
{
    if (p && (flag & 1))
        func_088E1B34(p);
}

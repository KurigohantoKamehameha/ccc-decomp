/* 0x088E1394 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Constructor: clears the first word and memsets the next 0x7C bytes; returns this. */
extern "C" void func_0898D2BC(void *, int, int); /* memset */

extern "C" int *func_088E1394(int *p)
{
    p[0] = 0;
    func_0898D2BC(p + 1, 0, 0x7C);
    return p;
}

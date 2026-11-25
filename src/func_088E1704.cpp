/* 0x088E1704 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Address of element i of a strided array (stride at +0xC, data at +0x10). */
struct Arr { int a, b, c; unsigned short stride; unsigned short x; char data[1]; };

extern "C" char *func_088E1704(Arr *p, int i)
{
    char *base = p->data;
    return base + p->stride * i;
}

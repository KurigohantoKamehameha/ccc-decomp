/* 0x088E1338 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Initialiser for an 8-word record (fields 2 and 4 default to 4 and 0x20); returns it. */
extern "C" int *func_088E1338(int *p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 4;
    p[3] = 0;
    p[4] = 0x20;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    return p;
}

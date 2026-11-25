/* 0x088E7408 — matches SNC 1.2.7503.0 -O2 -Xc=cp (only in C++ mode: in C the compiler
 * fills the branch delay slot differently).
 * Returns the free space of a scratch buffer if n bytes (rounded up to 4) still fit;
 * does not advance the buffer. */
extern "C" char *D_08A29770; /* buffer base */
extern "C" int D_08A2977C;   /* bytes used */
extern "C" int D_08A29780;   /* capacity */

extern "C" char *func_088E7408(int n)
{
    n = (n + 3) & ~3;
    if (D_08A2977C + n < D_08A29780)
        return D_08A29770 + D_08A2977C;
    return 0;
}

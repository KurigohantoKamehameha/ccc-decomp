/* 0x08916EC8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (result-variable form). */
struct S1;
struct S1 { int f0; };
extern "C" int sceKernelWaitEventFlag(int, int, int, int, int);
extern "C" int func_08916EC8(S1* p0){ int ret = 0x0; sceKernelWaitEventFlag(p0->f0, 0x4, 0x1, 0, 0); return ret; }

/* 0x08918CC0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (result-variable form). */
struct S1;
struct S1 { int f0; };
extern "C" int sceKernelUnlockMutex(int, int);
extern "C" int func_08918CC0(S1* p0){ int ret = 0x0; if (!(p0->f0 <= 0)) { sceKernelUnlockMutex(p0->f0, 0x1); } return ret; }

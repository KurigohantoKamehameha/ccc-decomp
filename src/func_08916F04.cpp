/* 0x08916F04 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (result-variable form). */
struct S1;
struct S1 { int f0; };
extern "C" int func_08916E30(S1*, int);
extern "C" int sceKernelSetEventFlag(int, int);
extern "C" int func_08916F04(S1* p0){ int ret = 0x0; func_08916E30(p0, 0x4); sceKernelSetEventFlag(p0->f0, 0x4); return ret; }

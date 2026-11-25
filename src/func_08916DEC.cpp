/* 0x08916DEC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (result-variable form). */
struct S1;
struct S1 { int f0; int f4; };
extern "C" int sceKernelClearEventFlag(int, int);
extern "C" int func_08918BA4(int);
extern "C" int func_08916DEC(S1* p0){ int ret = 0x0; sceKernelClearEventFlag(p0->f0, 0); func_08918BA4(p0->f4); return ret; }

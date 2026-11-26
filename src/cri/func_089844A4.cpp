/* 0x089844A4 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { int f0; };
extern "C" int sceKernelWaitEventFlagCB(int, int, int, int, int);
extern "C" int func_089844A4(S1* p0){ int r0 = sceKernelWaitEventFlagCB(p0->f0, 1, 33, (0 + 0), (0 + 0)); return r0; }

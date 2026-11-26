/* 0x08985F94 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
extern "C" int sceKernelDelayThreadCB(int);
extern "C" int func_08985F94(int p0){ int r0 = sceKernelDelayThreadCB((p0 * 1000)); return r0; }

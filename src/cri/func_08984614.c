/* 0x08984614 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
int sceKernelMemcpy(int, int, int);
void* func_08984614(int p0, int p1, int p2, int p3){ if (((unsigned int)p1 < (unsigned int)p3) != 0) { return (void*)((0 + 0) + 0); } int r0 = sceKernelMemcpy(p0, (p2 + 0), (p3 + 0)); return (void*)((r0 + 0) + 0); }

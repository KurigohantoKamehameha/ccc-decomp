/* 0x08984348 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
int sceKernelCpuSuspendIntr(void); void sceKernelCpuResumeIntr(int);
int func_08984348(int* p, int v){ int s = sceKernelCpuSuspendIntr(); int old = *p; *p = v; sceKernelCpuResumeIntr(s); return old; }

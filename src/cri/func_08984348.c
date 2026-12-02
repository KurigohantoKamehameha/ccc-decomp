int sceKernelCpuSuspendIntr(void); void sceKernelCpuResumeIntr(int);
int func_08984348(int* p, int v){ int s = sceKernelCpuSuspendIntr(); int old = *p; *p = v; sceKernelCpuResumeIntr(s); return old; }

extern "C" int sceKernelCpuSuspendIntr(void);
extern "C" int D_08AF2C3C; extern "C" int D_08AF2C40;
extern "C" void __malloc_lock(void *r){ int s = sceKernelCpuSuspendIntr(); if (D_08AF2C3C == 0) D_08AF2C40 = s; D_08AF2C3C++; }

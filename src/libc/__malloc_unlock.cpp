/* 0x08992070 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" void sceKernelCpuResumeIntr(int);
extern "C" int D_08AF2C3C; extern "C" int D_08AF2C40;
extern "C" void __malloc_unlock(void *r){ if (--D_08AF2C3C == 0) sceKernelCpuResumeIntr(D_08AF2C40); }

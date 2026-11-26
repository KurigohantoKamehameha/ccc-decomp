/* 0x0898618C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
unsigned long long sceKernelGetSystemTimeWide(void);
unsigned int func_0898618C(void){ return sceKernelGetSystemTimeWide() / 1000; }

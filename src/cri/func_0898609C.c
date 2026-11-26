/* 0x0898609C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
int sceKernelGetThreadId(int, int, int, int);
int func_0898609C(int a, int b, int c, int d){ return sceKernelGetThreadId(a, b, c, d); }

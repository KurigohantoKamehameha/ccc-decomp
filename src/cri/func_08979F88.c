/* 0x08979F88 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
int sceKernelCheckCallback();
int func_08979F50();
int func_08979F88(void){ sceKernelCheckCallback(); int r1 = func_08979F50(); return r1; }

/* 0x0899E1AC — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -frename-registers. */
extern int D_08AF5BD8[1]; extern int D_08A2C494; int sceKernelDeleteLwMutex(void*);
int func_0899E1AC(void){ D_08A2C494 = -1; return sceKernelDeleteLwMutex(D_08AF5BD8); }

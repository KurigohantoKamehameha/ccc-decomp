/* 0x0899E8F4 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -frename-registers. */
int sceKernelRegisterSubIntrHandler(int, int, void*, void*); int sceKernelEnableSubIntr(int, int); int sceKernelReleaseSubIntrHandler(int, int);
int func_0899E8F4(int no, void* h, void* arg){ int r; if (h != 0) { r = sceKernelRegisterSubIntrHandler(30, no, h, arg); if (r >= 0) r = sceKernelEnableSubIntr(30, no); } else r = sceKernelReleaseSubIntrHandler(30, no); return r; }

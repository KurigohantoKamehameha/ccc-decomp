int sceKernelRegisterSubIntrHandler(int, int, void*, void*); int sceKernelEnableSubIntr(int, int); int sceKernelReleaseSubIntrHandler(int, int);
int func_0899E8F4(int no, void* h, void* arg){ int r; if (h != 0) { r = sceKernelRegisterSubIntrHandler(30, no, h, arg); if (r >= 0) r = sceKernelEnableSubIntr(30, no); } else r = sceKernelReleaseSubIntrHandler(30, no); return r; }

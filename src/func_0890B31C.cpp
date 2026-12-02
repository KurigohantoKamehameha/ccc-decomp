extern "C" void func_0890B980(void);
extern "C" int func_0890B2F0(void);
extern "C" void func_0896E640(void);
extern "C" int sceKernelDelayThread(unsigned int);
extern "C" int sceKernelCheckCallback(void);
extern "C" void func_0890B31C(void){ for (;;) { func_0890B980(); if (!func_0890B2F0()) break; func_0896E640(); sceKernelDelayThread(1000); sceKernelCheckCallback(); } }

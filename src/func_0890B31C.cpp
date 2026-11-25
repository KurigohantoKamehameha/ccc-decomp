/* 0x0890B31C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Waits for a pending operation: polls, runs the audio update, sleeps 1 ms and services callbacks. */
extern "C" void func_0890B980(void);
extern "C" int func_0890B2F0(void);
extern "C" void func_0896E640(void);
extern "C" int sceKernelDelayThread(unsigned int);
extern "C" int sceKernelCheckCallback(void);
extern "C" void func_0890B31C(void){ for (;;) { func_0890B980(); if (!func_0890B2F0()) break; func_0896E640(); sceKernelDelayThread(1000); sceKernelCheckCallback(); } }

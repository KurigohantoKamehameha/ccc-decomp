/* 0x0890D8AC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Starts an async operation and waits for it, servicing audio and sleeping 10 ms. */
extern "C" void func_0897C1E8(int);
extern "C" void func_0897C300(int, int*);
extern "C" void func_0896E640(void);
extern "C" int sceKernelDelayThread(unsigned int);
extern "C" void func_0890D8AC(int x){ func_0897C1E8(x); for (;;) { int st; func_0897C300(x, &st); if (!st) break; func_0896E640(); sceKernelDelayThread(10000); } }

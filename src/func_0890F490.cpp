/* 0x0890F490 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Runs func_0890F790 for the 8 channels. */
extern "C" void func_0890F790(void*, void*, int);
extern "C" void func_0890F490(void* a, void* b){ int i; for (i = 0; i < 8; i++) func_0890F790(a, b, i); }

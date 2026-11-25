/* 0x089613E4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* func_0895DFB8(void);
extern "C" void func_0895E03C(void*);
extern "C" void func_089613E4(void){ void* p = func_0895DFB8(); if (p) func_0895E03C(p); }

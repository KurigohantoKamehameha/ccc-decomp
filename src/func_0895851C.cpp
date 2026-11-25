/* 0x0895851C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* func_089580C8(void);
extern "C" void func_089581BC(void*);
extern "C" void func_0895851C(void){ void* p = func_089580C8(); if (p) func_089581BC(p); }

/* 0x0895854C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* func_089580C8(void);
extern "C" void func_089581E0(void*);
extern "C" void func_0895854C(void){ void* p = func_089580C8(); if (p) func_089581E0(p); }

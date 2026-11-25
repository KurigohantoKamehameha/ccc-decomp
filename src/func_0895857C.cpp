/* 0x0895857C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* func_089580C8(void);
extern "C" void func_08958E48(void*);
extern "C" void func_0895857C(void){ void* p = func_089580C8(); if (p) func_08958E48(p); }

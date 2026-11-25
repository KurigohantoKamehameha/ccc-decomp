/* 0x089614A0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* func_0895DFB8(void);
extern "C" void func_0895E200(void*);
extern "C" void func_089614A0(void){ void* p = func_0895DFB8(); if (p) func_0895E200(p); }

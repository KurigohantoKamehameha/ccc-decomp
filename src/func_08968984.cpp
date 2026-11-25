/* 0x08968984 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* func_08967710(void);
extern "C" void func_08967D6C(void*);
extern "C" void func_08968984(void){ void* p = func_08967710(); if (p) func_08967D6C(p); }

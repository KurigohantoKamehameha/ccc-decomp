/* 0x08968954 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* func_08967710(void);
extern "C" void func_08967D14(void*);
extern "C" void func_08968954(void){ void* p = func_08967710(); if (p) func_08967D14(p); }

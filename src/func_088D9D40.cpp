/* 0x088D9D40 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* func_088D7A90(void);
extern "C" void func_088D7E34(void*);
extern "C" void func_088D9D40(void){ void* p = func_088D7A90(); if (p) func_088D7E34(p); }

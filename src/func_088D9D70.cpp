/* 0x088D9D70 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* func_088D7A90(void);
extern "C" void func_088D7E40(void*);
extern "C" void func_088D9D70(void){ void* p = func_088D7A90(); if (p) func_088D7E40(p); }

/* 0x0888D020 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A28BE8;
extern "C" int func_0888D40C(void*);
extern "C" int func_0888D020(void){ if (D_08A28BE8) return func_0888D40C(D_08A28BE8); return 0; }

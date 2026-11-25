/* 0x0896BA8C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A2B640;
extern "C" int func_0896BC4C(void*);
extern "C" int func_0896BA8C(void){ if (D_08A2B640) return func_0896BC4C(D_08A2B640); return 0; }

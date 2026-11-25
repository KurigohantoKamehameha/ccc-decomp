/* 0x0896BA24 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A2B640;
extern "C" int func_0896BBE4(void*);
extern "C" int func_0896BA24(void){ if (D_08A2B640) return func_0896BBE4(D_08A2B640); return 0; }

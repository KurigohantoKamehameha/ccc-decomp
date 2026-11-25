/* 0x08872D34 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A28780;
extern "C" int func_088730A4(void*);
extern "C" int func_08872D34(void){ if (D_08A28780) return func_088730A4(D_08A28780); return -1; }

/* 0x08872C54 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A28780;
extern "C" int func_088730AC(void*);
extern "C" int func_08872C54(void){ if (D_08A28780) return func_088730AC(D_08A28780); return 0; }

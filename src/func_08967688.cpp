/* 0x08967688 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A2B620;
extern "C" int func_08968034(void*);
extern "C" int func_08967688(void){ if (D_08A2B620) return func_08968034(D_08A2B620); return 0; }

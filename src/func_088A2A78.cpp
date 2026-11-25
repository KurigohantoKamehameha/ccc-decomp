/* 0x088A2A78 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A28F20;
extern "C" int func_088A2CB0(void*);
extern "C" int func_088A2A78(void){ if (D_08A28F20) return func_088A2CB0(D_08A28F20); return 0; }

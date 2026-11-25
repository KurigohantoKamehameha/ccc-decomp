/* 0x088A2AE0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A28F20;
extern "C" int func_088A2F4C(void*);
extern "C" int func_088A2AE0(void){ if (D_08A28F20) return func_088A2F4C(D_08A28F20); return 0; }

/* 0x088A2AB4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A28F20;
extern "C" void func_088A2E8C(void*);
extern "C" void func_088A2AB4(void){ if (D_08A28F20) func_088A2E8C(D_08A28F20); }

/* 0x088A2A4C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A28F20;
extern "C" void func_088A2BD4(void*);
extern "C" void func_088A2A4C(void){ if (D_08A28F20) func_088A2BD4(D_08A28F20); }

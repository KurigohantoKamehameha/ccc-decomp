/* 0x088A2B1C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A28F20;
extern "C" int func_088A2F5C(void*);
extern "C" int func_088A2B1C(void){ if (D_08A28F20) return func_088A2F5C(D_08A28F20); return -1; }

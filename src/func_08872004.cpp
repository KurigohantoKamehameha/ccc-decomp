/* 0x08872004 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A28778;
extern "C" void func_088721EC(void*);
extern "C" void func_08872004(void){ if (D_08A28778) func_088721EC(D_08A28778); }

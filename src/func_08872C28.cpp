/* 0x08872C28 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A28780;
extern "C" void func_08872E10(void*);
extern "C" void func_08872C28(void){ if (D_08A28780) func_08872E10(D_08A28780); }

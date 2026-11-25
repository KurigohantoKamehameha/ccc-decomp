/* 0x08872C90 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A28780;
extern "C" void func_08872F24(void*);
extern "C" void func_08872C90(void){ if (D_08A28780) func_08872F24(D_08A28780); }

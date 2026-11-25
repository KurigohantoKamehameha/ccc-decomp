/* 0x0896765C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A2B620;
extern "C" void func_08967FA0(void*);
extern "C" void func_0896765C(void){ if (D_08A2B620) func_08967FA0(D_08A2B620); }

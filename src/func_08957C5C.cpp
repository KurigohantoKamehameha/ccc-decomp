/* 0x08957C5C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A2B530;
extern "C" void func_08957F4C(void*);
extern "C" void func_08957C5C(void){ if (D_08A2B530) func_08957F4C(D_08A2B530); }

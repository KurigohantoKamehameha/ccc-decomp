/* 0x08957CC4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A2B530;
extern "C" void func_08957FDC(void*);
extern "C" void func_08957CC4(void){ if (D_08A2B530) func_08957FDC(D_08A2B530); }

/* 0x08957CF0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A2B530;
extern "C" int func_08957FFC(void*);
extern "C" int func_08957CF0(void){ if (D_08A2B530) return func_08957FFC(D_08A2B530); return 0; }

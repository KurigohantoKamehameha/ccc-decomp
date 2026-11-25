/* 0x08957C88 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08A2B530;
extern "C" int func_08957F94(void*);
extern "C" int func_08957C88(void){ if (D_08A2B530) return func_08957F94(D_08A2B530); return 0; }

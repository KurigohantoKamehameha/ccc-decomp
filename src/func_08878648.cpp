/* 0x08878648 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08B64F90;
extern "C" int func_08878C68(void*);
extern "C" int func_08878648(void){ if (D_08B64F90) return func_08878C68(D_08B64F90); return 0; }

/* 0x088977C4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* D_08B65510;
extern "C" int func_08898674(void*);
extern "C" int func_088977C4(void){ if (D_08B65510) return func_08898674(D_08B65510); return 0; }

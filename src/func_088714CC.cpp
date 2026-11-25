/* 0x088714CC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A28760;
extern "C" int func_088E1994(int);
extern "C" int func_0887151C(int);
extern "C" void func_088714CC(void){ if (D_08A28760 != 0) { return; } int r0 = func_088E1994(0x58); if (r0 == 0) { return; } func_0887151C(r0); return; }

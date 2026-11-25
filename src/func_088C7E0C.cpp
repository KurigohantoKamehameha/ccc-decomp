/* 0x088C7E0C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A294A8;
extern "C" int func_088E1994(int);
extern "C" int func_088C7E5C(int);
extern "C" void func_088C7E0C(void){ if (D_08A294A8 != 0) { return; } int r0 = func_088E1994(0x54); if (r0 == 0) { return; } func_088C7E5C(r0); return; }

/* 0x088C56D4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A29448;
extern "C" int func_088E1994(int);
extern "C" int func_088C5724(int);
extern "C" void func_088C56D4(void){ if (D_08A29448 != 0) { return; } int r0 = func_088E1994(0x54); if (r0 == 0) { return; } func_088C5724(r0); return; }

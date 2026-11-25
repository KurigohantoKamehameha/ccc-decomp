/* 0x088C5104 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A29440;
extern "C" int func_088E1994(int);
extern "C" int func_088C5154(int);
extern "C" void func_088C5104(void){ if (D_08A29440 != 0) { return; } int r0 = func_088E1994(0x54); if (r0 == 0) { return; } func_088C5154(r0); return; }

/* 0x0888DACC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A28C10;
extern "C" int func_088E1994(int);
extern "C" int func_0888DB1C(int);
extern "C" void func_0888DACC(void){ if (D_08A28C10 != 0) { return; } int r0 = func_088E1994(0x200); if (r0 == 0) { return; } func_0888DB1C(r0); return; }

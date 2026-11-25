/* 0x0893A76C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_0893A9B0(int);
extern "C" int func_088E1B34(int);
extern "C" void func_0893A76C(int p0, int p1){ if (p0 == 0) { return; } func_0893A9B0(p0); if ((p1 & 0x1) == 0) { return; } func_088E1B34(p0); return; }

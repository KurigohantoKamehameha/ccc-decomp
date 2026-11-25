/* 0x0880559C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08805648(int);
extern "C" int func_088E1B34(int);
extern "C" void func_0880559C(int p0, int p1){ if (p0 == 0) { return; } func_08805648(p0); if ((p1 & 0x1) == 0) { return; } func_088E1B34(p0); return; }

/* 0x0880F4B8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_0880F730(int);
extern "C" int func_088E1B34(int);
extern "C" void func_0880F4B8(int p0, int p1){ if (p0 == 0) { return; } func_0880F730(p0); if ((p1 & 0x1) == 0) { return; } func_088E1B34(p0); return; }

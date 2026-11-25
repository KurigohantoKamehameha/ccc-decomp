/* 0x088D9A74 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_0893A76C(int, int);
extern "C" int func_088E1B34(int);
extern "C" void func_088D9A74(int p0, int p1){ if (p0 == 0) { return; } func_0893A76C((p0 + 224), 0x2); if ((p1 & 0x1) == 0) { return; } func_088E1B34(p0); return; }

/* 0x088113F0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088115F0();
extern "C" int func_08811674(int);
extern "C" int func_088114E8(int);
extern "C" void func_088113F0(int p0){ int r0 = func_088115F0(); if (r0 == 0) { return; } int r1 = func_08811674(p0); if (r1 == 0) { return; } func_088114E8(p0); return; }

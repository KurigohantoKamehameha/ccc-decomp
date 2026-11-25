/* 0x088B5EF4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088E1994(int);
extern "C" int func_088B5F80(int, int);
extern "C" void func_088B5EF4(int p0){ int r0 = func_088E1994(0x6C); if (r0 == 0) { return; } func_088B5F80(r0, p0); return; }

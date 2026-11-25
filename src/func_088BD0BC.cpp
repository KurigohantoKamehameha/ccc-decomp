/* 0x088BD0BC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088BD080();
extern "C" int func_08805734(int, int);
extern "C" void func_088BD0BC(void){ int r0 = func_088BD080(); if (r0 < 0) { return; } func_08805734(r0, 0x1); return; }

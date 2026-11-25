/* 0x08957A5C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08957BA0();
extern "C" int func_08957C5C();
extern "C" int func_08957A5C(void){ int r0 = func_08957BA0(); if (r0 == 0) { return 0; } func_08957C5C(); return 0x1; }

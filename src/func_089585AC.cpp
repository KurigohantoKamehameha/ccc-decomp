/* 0x089585AC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_089580C8();
extern "C" int func_089581E8(int);
extern "C" int func_089585AC(void){ int r0 = func_089580C8(); if (r0 == 0) { return 0; } int r1 = func_089581E8(r0); return r1; }

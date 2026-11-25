/* 0x08806CD0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08805190();
extern "C" int func_088057A0(int);
extern "C" int func_08806CD0(void){ int r0 = func_08805190(); if (r0 == 0) { return 0; } int r1 = func_088057A0(0x42); if (r1 == 0) { return 0; } return 0x1; }

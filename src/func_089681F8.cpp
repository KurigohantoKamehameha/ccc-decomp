/* 0x089681F8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08967710();
extern "C" int func_089677BC(int);
extern "C" int func_089613E4();
extern "C" void func_089681F8(void){ int r0 = func_08967710(); if (r0 == 0) { return; } func_089677BC(r0); func_089613E4(); return; }

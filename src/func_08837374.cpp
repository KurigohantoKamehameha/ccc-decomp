/* 0x08837374 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (result-variable form). */
extern "C" int func_08837338();
extern "C" int func_08837374(int p0){ int ret = -1; int r0 = func_08837338(); if (r0 != 0) { ret = (p0 - 20); } return ret; }

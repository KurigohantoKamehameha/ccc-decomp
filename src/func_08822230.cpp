/* 0x08822230 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (result-variable form). */
extern "C" int func_08829600(int);
extern "C" int func_08822230(int p0, int p1){ int ret; int r0 = func_08829600(p1); int r1 = func_08829600(p0); if (((r0 - r1) < 4) == 0) { ret = 0x0; } else { if (((r0 - r1) < -1) != 0) { ret = 0x2; } else { ret = 0x1; } } return ret; }

/* 0x088BC498 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088BC3FC();
extern "C" int func_088BC424();
extern "C" int func_088BC44C(int, int);
extern "C" int func_088BC498(int p0){ if (p0 == 0) { return 0; } int r0 = func_088BC3FC(); int r1 = func_088BC424(); int r2 = func_088BC44C(r0, p0); if (r2 != 0) { return 0; } int r3 = func_088BC44C(r1, p0); if (r3 != 0) { return 0; } return 0x1; }

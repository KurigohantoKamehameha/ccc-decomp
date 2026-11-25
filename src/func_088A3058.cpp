/* 0x088A3058 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A29338;
extern "C" int func_088B8838(int, int);
extern "C" int func_088B6B50(int, int, int, int);
extern "C" void func_088A3058(int p0){ int r0 = func_088B8838((p0 + 80), D_08A29338); if (r0 != 0) { return; } func_088B6B50((p0 + 80), 0xD, 0x1, 0); return; }

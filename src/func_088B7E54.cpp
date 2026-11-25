/* 0x088B7E54 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A29358;
extern "C" int func_088B8A24();
extern "C" int func_088B75CC(int, int, int);
extern "C" void func_088B7E54(int p0, int p1){ int r0 = func_088B8A24(); if (r0 == 0) { return; } func_088B75CC(p0, p1, D_08A29358); return; }

/* 0x088339E8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (result-variable form). */
extern "C" int func_088220EC(int);
extern "C" int func_08834E6C(int);
extern "C" int func_08833854(int, int);
extern "C" int func_088339E8(int p0, int p1){ int ret = 0x0; int r0 = func_088220EC(p1); if (!(r0 == -1)) { int r1 = func_08834E6C(p1); int r2 = func_08833854(p0, r1); ret = r2; } return ret; }

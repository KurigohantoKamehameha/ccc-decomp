/* 0x088CB924 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088CBD48();
extern "C" int func_088CBD64(int);
extern "C" int func_089685D0(int, int);
extern "C" int func_088CB924(int p0){ int r0 = func_088CBD48(); int r1 = func_088CBD64(p0); int r2 = func_089685D0(r0, r1); return r2; }

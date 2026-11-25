/* 0x088086B0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08808714(int);
extern "C" int func_088F1120(int, int, int);
extern "C" int func_088086B0(int p0, int p1){ if (p1 == 0) { return 0; } func_08808714(p0); func_088F1120(p1, p0, 0); return 0x1; }

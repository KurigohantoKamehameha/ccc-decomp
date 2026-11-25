/* 0x0881F174 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088F0664(int);
extern "C" int func_088E1B34(int);
extern "C" void func_0881F174(int p0){ if (p0 == 0) { return; } func_088F0664((p0 + 4)); func_088E1B34(p0); return; }

/* 0x0888C9C0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char func_088B6764[];
extern "C" int func_08988760(int, int, int, void*, int, int);
extern "C" int func_088E1B34(int);
extern "C" void func_0888C9C0(int p0, int p1){ if (p0 == 0) { return; } func_08988760(p0, 0x3, 0x60, (&func_088B6764), 0, 0); if ((p1 & 0x1) == 0) { return; } func_088E1B34(p0); return; }

/* 0x0883C7DC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089B0910[];
extern "C" int func_0883C668(int, int, void*, int);
extern "C" void func_0883C7DC(int p0, int p1, int p2){ if (p2 < 0) { return; } if ((p2 < 4) == 0) { return; } func_0883C668(((p0 + (p2 << 7)) + 256), p1, (&D_089B0910), (p2 < 4)); return; }

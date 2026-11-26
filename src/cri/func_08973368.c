/* 0x08973368 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct P { int x, y; }; int func_08974404(int); int func_0897313C(int, struct P*, int);
int func_08973368(int a, int b, int c){ struct P s; s.x = 1; s.y = b; return func_0897313C(func_08974404(a), &s, c); }

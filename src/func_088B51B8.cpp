/* 0x088B51B8 — matches SNC 1.2.7503.0 -O2 CPP. */
struct S { char pad[0x60]; int f60; };
extern "C" void func_088E5CC8(int, int, int, int);
extern "C" void func_088B51B8(S *s, int a, int b){ int c = -1; if (a == 0 && b == 1) c = 2; else if (a == 1 && b == 2) c = 8; else if (a == 2 && b == 0) c = 9; else if (a == 0 && b == 2) c = 0xB; else if (a == 2 && b == 1) c = 0xA; else if (a == 1 && b == 0) c = 4; if (c >= 0) func_088E5CC8(s->f60, -1, c, 0); }

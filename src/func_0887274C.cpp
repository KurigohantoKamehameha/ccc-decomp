/* 0x0887274C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct R { int a, b, c; };
extern "C" void func_088726B8(struct R *, int);
extern "C" int func_0887274C(int a){ struct R r; func_088726B8(&r, a); return r.c; }

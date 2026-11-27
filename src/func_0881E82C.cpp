/* 0x0881E82C — matches SNC 1.2.7503.0 -O2 CPP. */
struct R { int a; int b; int c; int d; int e; };
extern "C" void func_08872898(struct R *, int, int, unsigned char);
extern "C" void func_088F06EC(int);
extern "C" void func_0881E82C(int a, int b, unsigned char c){ struct R r; func_08872898(&r, a, b, c); if (r.c) func_088F06EC(r.b); }

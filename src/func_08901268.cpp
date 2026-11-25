/* 0x08901268 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Size of a node's optional data block plus a fixed header (1, or 8 + the block size). */
struct E60 { int w[11]; int f2C; int w2[3]; };
struct Sk { int a[5]; E60* f14; };
struct E24 { int a, b, c; void* fC; int d, e; };
struct O { int f0; Sk* f4; char p8[0x140 - 8]; E24* f140; char p144[0x154 - 0x144]; float f154; char p158[0x1AC - 0x158]; float f1AC; char p1B0[0x1BC - 0x1B0]; float f1BC; char p1C0[4]; int f1C4; char p1C8[0x21C - 0x1C8]; float f21C; float f220; int f224; };
extern "C" int func_088F0FD8(E24*);
extern "C" int func_08901268(O* o, int i){ int n = 0; int j = o->f4->f14[i].f2C; if (j != -1) n = func_088F0FD8(&o->f140[j]) + 7; return n + 1; }

/* 0x088FDE00 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets the byte flag of the entry for an id (lookup func_088FBB04, then func_088FDDBC). */
struct E60 { int w[11]; int f2C; int w2[3]; };
struct Sk { int a[5]; E60* f14; };
struct E24 { int a, b, c; void* fC; int d, e; };
struct O { int f0; Sk* f4; char p8[0x140 - 8]; E24* f140; char p144[0x154 - 0x144]; float f154; char p158[0x1AC - 0x158]; float f1AC; char p1B0[0x1BC - 0x1B0]; float f1BC; char p1C0[4]; int f1C4; char p1C8[0x21C - 0x1C8]; float f21C; float f220; int f224; };
extern "C" int func_088FBB04(O*, int);
extern "C" void func_088FDDBC(O*, int, unsigned char);
extern "C" void func_088FDE00(O* o, int id, unsigned char v){ func_088FDDBC(o, func_088FBB04(o, id), v); }

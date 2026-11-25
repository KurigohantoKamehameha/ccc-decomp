/* 0x088FE820 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Format code (func_08908CB8) of the resource of entry i, -1 if none. */
struct E60 { int w[11]; int f2C; int w2[3]; };
struct Sk { int a[5]; E60* f14; };
struct E24 { int a, b, c; void* fC; int d, e; };
struct O { int f0; Sk* f4; char p8[0x140 - 8]; E24* f140; char p144[0x154 - 0x144]; float f154; char p158[0x1AC - 0x158]; float f1AC; char p1B0[0x1BC - 0x1B0]; float f1BC; char p1C0[4]; int f1C4; char p1C8[0x21C - 0x1C8]; float f21C; float f220; int f224; };
extern "C" E24* func_088FD62C(O*, int);
extern "C" int func_08908CB8(void*);
extern "C" int func_088FE820(O* o, int i){ int r = -1; E24* e = func_088FD62C(o, i); if (e) r = func_08908CB8(e->fC); return r; }

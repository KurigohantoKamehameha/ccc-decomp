/* 0x0890F210 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * True if either entry has its byte flag set. */
struct E8 { int a; unsigned char b; char p[3]; };
struct O { char pad[0x20]; E8 e[2]; };
extern "C" unsigned char func_0890F210(O* o){ unsigned char r = 0; int i; for (i = 0; i < 2; i++) r = r || o->e[i].b; return r; }

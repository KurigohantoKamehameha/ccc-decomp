/* 0x088E5A30 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Reads the first word of the last record of block k (0x34 or 0x28-byte records) plus a base offset. */
struct S34 { int x; char pad[0x30]; };
struct S28 { int x; char pad[0x24]; };
struct P2 { int a; char* b; };
struct H { short flags; short pad; int n4; int f8; P2* fC; };
struct O { char pad[0x30]; int f30; };
extern "C" int func_088E5A30(O* o, H* h, int k){ int fl = h->flags & 2; P2* p = &h->fC[k]; char* b = p->b; int a = p->a; if (fl) return ((S34*)b)[a - 1].x + o->f30; return ((S28*)b)[a - 1].x + o->f30; }

/* 0x0884CDBC — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct K2 { char pad[0x18]; int t; };
struct KS { int x; struct K2 *k; };
struct K { char pad[0xE8]; int m; char p2[0xF4 - 0xEC]; struct KS s; };
extern "C" unsigned char func_0884CDBC(struct K *s){ struct KS *a = &s->s; return a->k->t == 0x27 && s->m == 10; }

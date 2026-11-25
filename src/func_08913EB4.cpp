/* 0x08913EB4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Forwards to the embedded dialog (+0x48): func_08914BDC. */
struct M { unsigned char b0, b1; char p[2]; };
struct W { char pad[0x44]; void* vt; M m48; char p2[0x314 - 0x4C]; unsigned char b314; };
extern "C" void func_08914BDC(M*);
extern "C" void func_08913EB4(W* w){ func_08914BDC(&w->m48); }

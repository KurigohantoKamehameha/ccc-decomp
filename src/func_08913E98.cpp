/* 0x08913E98 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Forwards to the embedded dialog (+0x48): func_08914B7C. */
struct M { unsigned char b0, b1; char p[2]; };
struct W { char pad[0x44]; void* vt; M m48; char p2[0x314 - 0x4C]; unsigned char b314; };
extern "C" void func_08914B7C(M*);
extern "C" void func_08913E98(W* w){ func_08914B7C(&w->m48); }

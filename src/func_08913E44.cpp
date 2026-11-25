/* 0x08913E44 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Forwards to the embedded dialog (+0x48): func_08914AE4. */
struct M { unsigned char b0, b1; char p[2]; };
struct W { char pad[0x44]; void* vt; M m48; char p2[0x314 - 0x4C]; unsigned char b314; };
extern "C" void func_08914AE4(M*);
extern "C" void func_08913E44(W* w){ func_08914AE4(&w->m48); }

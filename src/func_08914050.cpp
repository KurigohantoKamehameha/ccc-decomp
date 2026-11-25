/* 0x08914050 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Constructor of a second dialog task (vtable D_08A2D0D8). */
struct M { unsigned char b0, b1; char p[2]; };
struct W { char pad[0x44]; void* vt; M m48; char p2[0x314 - 0x4C]; unsigned char b314; };
extern "C" char D_08A2D0D8[];
extern "C" void func_0890EF1C(W*, int);
extern "C" void func_08914DA0(M*);
extern "C" W* func_08914050(W* w){ func_0890EF1C(w, 0); w->vt = D_08A2D0D8; func_08914DA0(&w->m48); w->b314 = 0; return w; }

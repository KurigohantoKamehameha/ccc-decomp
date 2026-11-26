/* 0x0896F03C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct N { struct N* f0; struct N* f4; char p[0x18]; int f20; char q[0xC]; int f30; }; struct L { struct N* head; }; struct G { char p[4]; struct N* f4; struct N* f8; char q[0xC]; int f18; char r[4]; int f20; char s[0x18]; struct L* f3C; }; extern struct G* D_08AF0D30;
void func_0896ECC8(struct N*);
void func_0896F03C(struct N* n, int v){ struct N* p; if (D_08AF0D30 == 0) return; p = D_08AF0D30->f3C->head; func_0896ECC8(n); if (p == 0) { D_08AF0D30->f3C->head = n; } else { while (p->f4) p = p->f4; p->f4 = n; n->f0 = p; } n->f30 = v; n->f20 = 0; }

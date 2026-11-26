/* 0x08971B90 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct N { struct N* f0; struct N* f4; char p[0x18]; int f20; char q[0xC]; int f30; }; struct L { struct N* head; }; struct G { char p[4]; struct N* f4; struct N* f8; char q[0xC]; int f18; char r[4]; int f20; char s[0x18]; struct L* f3C; }; extern struct G* D_08AF0D30;
int func_0896F1FC(void); void func_0896F0D4(int, int); void func_0896F03C(void*, int); int func_08971A78(struct N*, int);
int func_08971B90(struct N* s, int a){ if (func_0896F1FC() != 0) return 0; if (((int*)s)[6] == 0) return 0; func_0896F0D4(((int*)s)[2], a); func_0896F03C(s, a); while (func_08971A78(D_08AF0D30->f8, 0) != 0) ; return 1; }

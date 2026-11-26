/* 0x08985FB8 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct T { int f0; void (*f4)(int); int f8; char p[0xC]; int f18, f1C; }; struct H { struct T* t; };
int func_08985FB8(int a, struct H* h){ struct T* t = h->t; t->f18 = 1; if (t->f4) t->f4(t->f8); t->f1C = 1; return 0; }

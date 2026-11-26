/* 0x08977A08 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct R { int a, b, c, d, e, f; }; struct S { char p[0x258]; int (*f258)(int, struct R*); int f25C; }; struct T { int a, b, c, d; char p[4]; int f14; };
int func_08977A08(struct S* s, struct T* t){ struct R r; if (s->f258 == 0) return 1; r.a = t->a; r.b = t->b; r.c = t->c; r.d = 0; r.e = 0; r.f = t->f14; t->d = s->f258(s->f25C, &r); return t->d != 0; }

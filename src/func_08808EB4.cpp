/* 0x08808EB4 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S { char p0[0x14]; int a; char p1[0x3F0 - 0x18]; int b; char p2[0x5DC - 0x3F4]; void *ptr; char p3[0x630 - 0x5E0]; int c; };
extern "C" void func_08810700(void *, void *, struct S *, int, float);
extern "C" void func_08808EB4(struct S *s){ s->ptr = &s->c; func_08810700(&s->c, &s->b, s, s->a, 3.0f); }

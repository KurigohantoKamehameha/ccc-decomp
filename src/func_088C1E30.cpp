/* 0x088C1E30 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S { char pad[0x150]; int m; };
extern "C" void func_088C5F7C(void *, int, unsigned char);
extern "C" void func_088C1E30(struct S *s, int a, unsigned char b){ func_088C5F7C(&s->m, a, b); }

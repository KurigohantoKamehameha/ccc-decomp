/* 0x0880BAC0 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S { char pad[0x1BA8]; int on; int b; int c; int d; float z; float a; };
extern "C" void func_0880BAC0(struct S *s, int a, int b, int c, int d){ s->on = 1; s->b = b; s->c = c; s->d = d; s->z = 0.0f; s->a = (float)a; }

/* 0x0882E02C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S { char pad[0x48]; int f; char p[0x528 - 0x4C]; int a, b; float x, y; int c; float z; };
extern "C" void func_0882E02C(struct S *s, int a, int b, float x, float y, int c, float z){ s->a = a; s->b = b; s->x = x; s->y = y; s->c = c; s->z = z; s->f |= 0x20; }

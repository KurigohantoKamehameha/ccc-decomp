/* 0x0884DC48 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S { char pad[0x388]; int a, b; float x, y, z; };
extern "C" void func_0884DC48(struct S *s, int a, int b, float x, float y, float z){ s->a = a; s->b = b; s->x = x; s->y = y; s->z = z; }

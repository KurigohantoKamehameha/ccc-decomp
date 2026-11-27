/* 0x089482FC — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct T { char pad[0x10]; float x, y, z; };
struct S { int a; struct T *t; };
extern "C" void func_089482FC(struct S *s, float x, float y, float z){ struct T *t = s->t; t->x = x; t->y = y; t->z = z; }

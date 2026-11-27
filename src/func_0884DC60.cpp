/* 0x0884DC60 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S { char pad[0x39C]; float a, b, c, d; };
extern "C" void func_0884DC60(struct S *s, float a, float b, float c, float d){ s->a = a; s->b = b; s->c = c; s->d = d; }

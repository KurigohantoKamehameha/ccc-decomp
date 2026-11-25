/* 0x088E3078 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Applies a light description (type, colours for 3 components, position) through the GU light calls. */
struct S { unsigned char a, b, c; int w4; int f8[1]; };
extern "C" void func_089970DC(int, int, int);
extern "C" void func_089970A0(int, int, int, int*);
extern "C" void func_088E3078(S* s){ func_089970DC(s->a, 1, s->w4); func_089970DC(s->a, 2, s->w4); func_089970DC(s->a, 4, s->w4); func_089970A0(s->a, s->b, s->c, s->f8); }

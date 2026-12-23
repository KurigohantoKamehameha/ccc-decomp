struct A { int a; int b; };
extern "C" struct A *Motion_Ctor(struct A *s){ s->a = 0; s->b = -1; return s; }

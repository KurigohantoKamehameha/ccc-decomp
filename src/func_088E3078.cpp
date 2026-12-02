struct S { unsigned char a, b, c; int w4; int f8[1]; };
extern "C" void func_089970DC(int, int, int);
extern "C" void func_089970A0(int, int, int, int*);
extern "C" void func_088E3078(S* s){ func_089970DC(s->a, 1, s->w4); func_089970DC(s->a, 2, s->w4); func_089970DC(s->a, 4, s->w4); func_089970A0(s->a, s->b, s->c, s->f8); }

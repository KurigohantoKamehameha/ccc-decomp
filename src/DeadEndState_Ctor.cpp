struct P { int a, b; };
extern "C" const P D_089B4D8C;
struct T { P x; P y; int f10; unsigned char b14; unsigned char b15; };
extern "C" T *DeadEndState_Ctor(T *t){ t->x = D_089B4D8C; t->y = D_089B4D8C; t->f10 = 0; t->b14 = 1; t->b15 = 0; return t; }

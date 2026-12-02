/* 0x089A3D5C — matches SNC 1.2.7503.0 -O2 CPP. */
struct P { int a, b; };
extern "C" const P D_089BABB0;
struct T { P x; P y; int f10; unsigned char b14; unsigned char b15; };
extern "C" T *func_089A3D5C(T *t){ t->x = D_089BABB0; t->y = D_089BABB0; t->f10 = 0; t->b14 = 1; t->b15 = 0; return t; }


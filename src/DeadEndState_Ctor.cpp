struct P { int a, b; };
extern "C" const P D_089B4D8C;
struct T { P current; P previous; int phase; unsigned char busy; unsigned char finished; };
extern "C" T *DeadEndState_Ctor(T *t){ t->current = D_089B4D8C; t->previous = D_089B4D8C; t->phase = 0; t->busy = 1; t->finished = 0; return t; }

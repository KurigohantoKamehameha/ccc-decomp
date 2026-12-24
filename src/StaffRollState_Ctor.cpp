struct P { int a, b; };
extern "C" const P D_089BABB0;
struct T { P current; P previous; int phase; unsigned char f0; unsigned char finished; };
extern "C" T *StaffRollState_Ctor(T *t){ t->current = D_089BABB0; t->previous = D_089BABB0; t->phase = 0; t->f0 = 1; t->finished = 0; return t; }

struct S { int a; int f4; };
struct T { unsigned int f0; int f4; unsigned char b8; };
extern "C" void Model_CreateInstanceData(T*, int);
extern "C" void Model_InitFrom(T* t, S* s, unsigned int fl, unsigned char b){ t->b8 = 1; t->f4 = s->f4; t->f0 |= fl; Model_CreateInstanceData(t, b); }

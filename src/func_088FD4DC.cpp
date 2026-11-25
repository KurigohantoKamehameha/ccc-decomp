/* 0x088FD4DC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Binds a source to an instance: marks it, copies the source handle, sets flags and runs func_088FEF5C. */
struct S { int a; int f4; };
struct T { unsigned int f0; int f4; unsigned char b8; };
extern "C" void func_088FEF5C(T*, int);
extern "C" void func_088FD4DC(T* t, S* s, unsigned int fl, unsigned char b){ t->b8 = 1; t->f4 = s->f4; t->f0 |= fl; func_088FEF5C(t, b); }

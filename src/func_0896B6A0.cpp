/* 0x0896B6A0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct X { char pad[0x160]; };
struct B { int a; unsigned int flags; };
struct D : X, B {};
extern "C" D *func_08967710();
extern "C" void func_0896B6A0(void){ D *d = func_08967710(); if (d) { B *b = d; if (b) b->flags &= ~0x100000; } }


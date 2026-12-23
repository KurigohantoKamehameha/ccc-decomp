struct S { char pad[0x34]; int v; };
extern "C" void ScrollBar_SetLayer(S* s, int x){ s->v = x; }

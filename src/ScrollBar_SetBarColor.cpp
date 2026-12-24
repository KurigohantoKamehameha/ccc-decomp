struct S { char pad[0x28]; int v; };
extern "C" void ScrollBar_SetBarColor(S* s, int x){ s->v = x; }

struct S { char pad[0x38]; int v; };
extern "C" void ScrollBar_SetPriority(S* s, int x){ s->v = x; }

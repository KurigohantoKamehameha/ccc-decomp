struct S { char pad[0x10]; int v; };
extern "C" void SaveMenu_SetPhase(S* s, int x){ s->v = x; }

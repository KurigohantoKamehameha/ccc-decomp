struct S { char pad[0xD4]; int v; };
extern "C" void Effect_RequestEnd(S* s){ s->v = 1; }

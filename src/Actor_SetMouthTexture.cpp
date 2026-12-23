struct S { char pad[0x9D4]; int v; };
extern "C" void Actor_SetMouthTexture(S* s, int x){ s->v = x; }

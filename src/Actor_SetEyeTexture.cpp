struct S { char pad[0x9B4]; int v; };
extern "C" void Actor_SetEyeTexture(S* s, int x){ s->v = x; }

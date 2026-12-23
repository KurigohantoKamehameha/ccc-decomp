struct S { char pad[0x220]; int v; };
extern "C" void LookAt_SetMode(S* s, int x){ s->v = x; }

struct S { char pad[0x4]; int v; };
extern "C" int MovieRing_GetState(S* s){ return s->v; }

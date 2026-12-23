struct S { char pad[0x4]; int v; };
extern "C" int IntRing_GetSize(S* s){ return s->v; }

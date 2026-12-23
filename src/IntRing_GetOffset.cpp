struct S { char pad[0x8]; int v; };
extern "C" int IntRing_GetOffset(S* s){ return s->v; }

struct S { char pad[0x8]; int v; };
extern "C" int CharaAnimPaks_GetCount(S* s){ return s->v; }

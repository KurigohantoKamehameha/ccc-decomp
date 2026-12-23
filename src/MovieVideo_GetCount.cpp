struct S { char pad[0x1C]; int v; };
extern "C" int MovieVideo_GetCount(S* s){ return s->v; }

struct S { char pad[0x28]; int v; };
extern "C" int MovieVideo_GetMode(S* s){ return s->v; }

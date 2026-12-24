struct S { char pad[0x38]; int v; };
extern "C" int ScrollBar_GetPriority(S* s){ return s->v; }

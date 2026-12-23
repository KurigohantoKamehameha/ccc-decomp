struct S { char pad[0x1C]; int v; };
extern "C" int Install_GetPhase(S* s){ return s->v; }

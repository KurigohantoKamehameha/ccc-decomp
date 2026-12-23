struct S { char pad[0xEC]; int v; };
extern "C" int Battle_GetChain(S* s){ return s->v; }

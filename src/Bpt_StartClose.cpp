struct S { char pad[0x48]; int v; };
extern "C" void Bpt_StartClose(S* s){ s->v = 2; }

struct S { char pad[0x1B4]; int v; };
extern "C" void BgField_SetTrapEnterSub(S* s, int x){ s->v = x; }

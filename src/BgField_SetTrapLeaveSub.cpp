struct S { char pad[0x1B8]; int v; };
extern "C" void BgField_SetTrapLeaveSub(S* s, int x){ s->v = x; }

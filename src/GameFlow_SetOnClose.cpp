struct S { char pad[0x8]; int v; };
extern "C" void GameFlow_SetOnClose(S* s, int x){ s->v = x; }

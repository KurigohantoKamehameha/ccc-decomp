struct S { char pad[0xC]; int v; };
extern "C" void GameFlow_SetOnOpened(S* s, int x){ s->v = x; }

struct S { char pad[0x24]; int v; };
extern "C" void FadeRect_SetDuration(S* s, int x){ s->v = x; }

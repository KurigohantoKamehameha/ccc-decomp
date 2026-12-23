struct S { char pad[0x20]; int v; };
extern "C" void FadeRect_FadeOut(S* s){ s->v = 2; }

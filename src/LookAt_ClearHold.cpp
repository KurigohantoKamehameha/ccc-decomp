struct S { char pad[0x238]; unsigned int v; };
extern "C" void LookAt_ClearHold(S* s){ s->v &= ~0x4; }

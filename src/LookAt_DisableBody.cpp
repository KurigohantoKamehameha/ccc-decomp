struct S { char pad[0x238]; unsigned int v; };
extern "C" void LookAt_DisableBody(S* s){ s->v |= 0x20; }

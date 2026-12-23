struct S { char pad[0x2CF8]; unsigned char v; };
extern "C" void EventRes_DisableActors(S* s){ s->v = 0; }

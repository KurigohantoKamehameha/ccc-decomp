struct S { char pad[0x1C4]; unsigned char v; };
extern "C" void Event_SetBusy(S* s){ s->v = 1; }

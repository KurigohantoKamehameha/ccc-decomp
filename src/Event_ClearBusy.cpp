struct S { char pad[0x1C4]; unsigned char v; };
extern "C" void Event_ClearBusy(S* s){ s->v = 0; }

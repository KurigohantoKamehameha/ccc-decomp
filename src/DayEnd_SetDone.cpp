struct S { char pad[0xCC]; unsigned char v; };
extern "C" void DayEnd_SetDone(S* s){ s->v = 1; }

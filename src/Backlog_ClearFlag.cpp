struct S { char pad[0xE8]; int v; };
extern "C" void Backlog_ClearFlag(S* s){ s->v = 0; }

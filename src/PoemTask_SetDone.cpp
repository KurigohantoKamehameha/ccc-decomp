struct S { char pad[0xCC]; unsigned char v; };
extern "C" void PoemTask_SetDone(S* s){ s->v = 1; }

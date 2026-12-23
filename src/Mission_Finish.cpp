struct S { char pad[0xD0]; unsigned char v; };
extern "C" void Mission_Finish(S* s){ s->v = 1; }

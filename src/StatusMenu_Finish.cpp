struct S { char pad[0xFB8]; unsigned char v; };
extern "C" void StatusMenu_Finish(S* s){ s->v = 1; }

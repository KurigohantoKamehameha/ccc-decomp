struct S { char pad[0x2B8]; unsigned char v; };
extern "C" void SaveMenu_Finish(S* s){ s->v = 1; }

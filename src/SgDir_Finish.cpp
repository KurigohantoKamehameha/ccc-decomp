struct S { char pad[0x21C]; unsigned char v; };
extern "C" void SgDir_Finish(S* s){ s->v = 1; }

struct S { char pad[0xAC4]; unsigned char v; };
extern "C" void ItemMenu_Finish(S* s){ s->v = 1; }

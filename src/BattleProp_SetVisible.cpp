struct S { char pad[0xD]; unsigned char v; };
extern "C" void BattleProp_SetVisible(S* s, unsigned char x){ s->v = x; }

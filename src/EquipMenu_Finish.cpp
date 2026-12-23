struct S { char pad[0xB00]; unsigned char v; };
extern "C" void EquipMenu_Finish(S* s){ s->v = 1; }

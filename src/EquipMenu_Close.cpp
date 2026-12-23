struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08B64F80;
extern "C" void EquipMenu_Close(void){ if (D_08B64F80) { D_08B64F80->v = 1; D_08B64F80 = 0; } }

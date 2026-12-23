struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08A290D0;
extern "C" void StatusMenu_Close(void){ if (D_08A290D0) { D_08A290D0->v = 1; D_08A290D0 = 0; } }

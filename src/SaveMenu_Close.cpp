struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08A28D70;
extern "C" void SaveMenu_Close(void){ if (D_08A28D70) { D_08A28D70->v = 1; D_08A28D70 = 0; } }

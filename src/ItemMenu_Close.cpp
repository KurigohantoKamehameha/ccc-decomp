struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08A28B28;
extern "C" void ItemMenu_Close(void){ if (D_08A28B28) { D_08A28B28->v = 1; D_08A28B28 = 0; } }

struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08B65650;
extern "C" void MyRoom_Detach(void){ if (D_08B65650) { D_08B65650->v = 1; D_08B65650 = 0; } }

struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08B65510;
extern "C" void Osioki_Close(void){ if (D_08B65510) { D_08B65510->v = 1; D_08B65510 = 0; } }

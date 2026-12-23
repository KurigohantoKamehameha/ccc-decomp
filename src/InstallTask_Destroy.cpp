struct T { char pad[0x34]; unsigned char b34; };
extern "C" T* D_08A29AA8;
extern "C" void InstallTask_Destroy(void){ if (D_08A29AA8) D_08A29AA8->b34 = 1; D_08A29AA8 = 0; }

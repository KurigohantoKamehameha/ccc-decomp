struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; };
extern "C" S1* D_08A29428;
extern "C" void AreaTitle_Close(void){ if (!(D_08A29428 == 0)) { D_08A29428->f34 = 0x1; } D_08A29428 = 0; return; }

struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; };
extern "C" S1* D_08A28D60;
extern "C" void Reizyu_Close(void){ if (!(D_08A28D60 == 0)) { D_08A28D60->f34 = 0x1; } D_08A28D60 = 0; return; }

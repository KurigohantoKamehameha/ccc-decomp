struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; };
extern "C" S1* D_08A29620;
extern "C" void func_088D460C(void){ if (!(D_08A29620 == 0)) { D_08A29620->f34 = 0x1; } D_08A29620 = 0; return; }

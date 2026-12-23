struct S1;
struct S1 { char pad0[0x30]; int f30; };
extern "C" void SaveDialog_SetupMode4(int p0, S1* p1){ p1->f30 = 0x4; }

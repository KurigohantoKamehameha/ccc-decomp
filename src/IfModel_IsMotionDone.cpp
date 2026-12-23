struct S1;
struct S2;
struct S1 { char pad0[0x48]; S2* f48; char pad4C[0x4]; int f50; };
struct S2 { int f0; };
extern "C" S1* D_08A289C4;
extern "C" int IfModel_IsMotionDone(void){ if (D_08A289C4 == 0) { return 0; } if (D_08A289C4->f50 != 0xA) { return 0; } if ((D_08A289C4->f48->f0 & 0x2) == 0) { return 0; } return 0x1; }

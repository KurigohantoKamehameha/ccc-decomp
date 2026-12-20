struct S1;
struct S1 { char pad0[0x50]; int f50; };
extern "C" S1* D_08A289A8;
extern "C" int GameOver_IsDone(void){ if (D_08A289A8 == 0) { return 0; } return (D_08A289A8->f50 & 0x1); }

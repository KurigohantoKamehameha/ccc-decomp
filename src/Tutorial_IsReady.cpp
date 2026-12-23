struct S1;
struct S1 { char pad0[0x4C]; int f4C; };
extern "C" int Tutorial_IsReady(S1* p0){ if (p0->f4C != 0x4) { return 0; } return 0x1; }

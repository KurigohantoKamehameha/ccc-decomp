struct S1;
struct S1 { char pad0[0x15C]; int f15C; int f160; };
extern "C" int BgField_AnimPartsBegin(S1* p0){ if (((p0->f160 - p0->f15C) / 0x260) != 0) { return p0->f15C; } return 0; }

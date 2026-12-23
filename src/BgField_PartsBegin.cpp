struct S1;
struct S1 { char pad0[0x150]; int f150; int f154; };
extern "C" int BgField_PartsBegin(S1* p0){ if (((p0->f154 - p0->f150) / 0x30) != 0) { return p0->f150; } return 0; }

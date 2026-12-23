struct S1;
struct S1 { char pad0[0xAD0]; unsigned char fAD0; };
extern "C" int Actor_IsMoveDone(S1* p0){ if (p0->fAD0 != 0) { return 0; } return 0x1; }
